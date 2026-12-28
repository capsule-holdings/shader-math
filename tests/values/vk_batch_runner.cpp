// Runs compute kernels on the first Vulkan device (lavapipe in CI), or with
// --vendor on the first device of that PCI vendor id (10de is NVIDIA), for
// tests/values/run.py: binding 0 is the input buffer (read-only), binding 1
// the output buffer, both arrays of uint.
//
//   vk_batch_runner [--vendor <hex>] <input.bin> <output words> <groups> (<kernel.spv> <output.bin>)...
//
// Exits 77 when the device lacks 16- / 64-bit types.
#include <vulkan/vulkan.h>

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

namespace {

void check(VkResult r, const char* what) {
    if (r == VK_SUCCESS) return;
    std::fprintf(stderr, "%s failed: %d\n", what, static_cast<int>(r));
    std::exit(1);
}

std::vector<char> read_file(const char* path) {
    std::ifstream f(path, std::ios::binary);
    std::vector<char> d((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    if (d.empty() || d.size() % 4 != 0) {
        std::fprintf(stderr, "cannot read %s\n", path);
        std::exit(1);
    }
    return d;
}

struct Buffer {
    VkBuffer buf;
    void* map;
};

Buffer make_buffer(VkPhysicalDevice phys, VkDevice dev, VkDeviceSize size) {
    Buffer b{};
    VkBufferCreateInfo bci{};
    bci.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bci.size = size;
    bci.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
    check(vkCreateBuffer(dev, &bci, nullptr, &b.buf), "vkCreateBuffer");
    VkMemoryRequirements req;
    vkGetBufferMemoryRequirements(dev, b.buf, &req);
    VkPhysicalDeviceMemoryProperties mp;
    vkGetPhysicalDeviceMemoryProperties(phys, &mp);
    const VkMemoryPropertyFlags want =
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
    VkMemoryAllocateInfo mai{};
    mai.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    mai.allocationSize = req.size;
    mai.memoryTypeIndex = UINT32_MAX;
    for (uint32_t i = 0; i < mp.memoryTypeCount && mai.memoryTypeIndex == UINT32_MAX; ++i)
        if ((req.memoryTypeBits & (1u << i)) && (mp.memoryTypes[i].propertyFlags & want) == want)
            mai.memoryTypeIndex = i;
    VkDeviceMemory mem;
    check(vkAllocateMemory(dev, &mai, nullptr, &mem), "vkAllocateMemory");
    check(vkBindBufferMemory(dev, b.buf, mem, 0), "vkBindBufferMemory");
    check(vkMapMemory(dev, mem, 0, size, 0, &b.map), "vkMapMemory");
    return b;
}

}  // namespace

int main(int argc, char** argv) {
    unsigned long vendor = 0;
    if (argc > 2 && std::strcmp(argv[1], "--vendor") == 0) {
        vendor = std::strtoul(argv[2], nullptr, 16);
        argc -= 2;
        argv += 2;
    }
    if (argc < 6 || argc % 2 != 0) {
        std::fprintf(stderr,
                     "usage: vk_batch_runner [--vendor <hex>] <input.bin> <output words> <groups> "
                     "(<kernel.spv> <output.bin>)...\n");
        return 1;
    }
    const std::vector<char> input = read_file(argv[1]);
    const VkDeviceSize out_size = std::strtoull(argv[2], nullptr, 10) * 4;
    const auto groups = static_cast<uint32_t>(std::strtoul(argv[3], nullptr, 10));

    VkApplicationInfo app{};
    app.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    app.pApplicationName = "shader-math values";
    app.apiVersion = VK_API_VERSION_1_2;
    VkInstanceCreateInfo ici{};
    ici.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    ici.pApplicationInfo = &app;
    VkInstance instance;
    check(vkCreateInstance(&ici, nullptr, &instance), "vkCreateInstance");
    uint32_t ndev = 0;
    check(vkEnumeratePhysicalDevices(instance, &ndev, nullptr), "vkEnumeratePhysicalDevices");
    std::vector<VkPhysicalDevice> devices(ndev);
    if (ndev != 0) check(vkEnumeratePhysicalDevices(instance, &ndev, devices.data()), "vkEnumeratePhysicalDevices");
    VkPhysicalDevice phys = VK_NULL_HANDLE;
    VkPhysicalDeviceProperties props{};
    for (const VkPhysicalDevice d : devices) {
        vkGetPhysicalDeviceProperties(d, &props);
        if (vendor == 0 || props.vendorID == vendor) {
            phys = d;
            break;
        }
    }
    if (phys == VK_NULL_HANDLE) {
        std::fprintf(stderr, vendor ? "no Vulkan device of that vendor\n"
                                    : "no Vulkan device (install mesa-vulkan-drivers for lavapipe)\n");
        return 1;
    }
    std::fprintf(stderr, "device: %s\n", props.deviceName);

    uint32_t nqf = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(phys, &nqf, nullptr);
    std::vector<VkQueueFamilyProperties> qfs(nqf);
    vkGetPhysicalDeviceQueueFamilyProperties(phys, &nqf, qfs.data());
    uint32_t qf = 0;
    while (qf < nqf && !(qfs[qf].queueFlags & VK_QUEUE_COMPUTE_BIT)) ++qf;
    if (qf == nqf) {
        std::fprintf(stderr, "no compute queue\n");
        return 1;
    }

    VkPhysicalDeviceShaderFloat16Int8Features f16{};
    f16.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_FLOAT16_INT8_FEATURES;
    VkPhysicalDeviceFeatures2 feats{};
    feats.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
    feats.pNext = &f16;
    vkGetPhysicalDeviceFeatures2(phys, &feats);
    if (!f16.shaderFloat16 || !feats.features.shaderInt16 || !feats.features.shaderInt64 ||
        !feats.features.shaderFloat64) {
        std::fprintf(stderr, "SKIP: %s lacks 16- or 64-bit types\n", props.deviceName);
        return 77;
    }
    f16.shaderInt8 = VK_FALSE;
    feats.features = VkPhysicalDeviceFeatures{};
    feats.features.shaderInt16 = VK_TRUE;
    feats.features.shaderInt64 = VK_TRUE;
    feats.features.shaderFloat64 = VK_TRUE;

    const float prio = 1.0f;
    VkDeviceQueueCreateInfo qci{};
    qci.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    qci.queueFamilyIndex = qf;
    qci.queueCount = 1;
    qci.pQueuePriorities = &prio;
    VkDeviceCreateInfo dci{};
    dci.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    dci.pNext = &feats;
    dci.queueCreateInfoCount = 1;
    dci.pQueueCreateInfos = &qci;
    VkDevice dev;
    check(vkCreateDevice(phys, &dci, nullptr, &dev), "vkCreateDevice");
    VkQueue queue;
    vkGetDeviceQueue(dev, qf, 0, &queue);

    const Buffer in = make_buffer(phys, dev, input.size());
    const Buffer out = make_buffer(phys, dev, out_size);
    std::memcpy(in.map, input.data(), input.size());

    VkDescriptorSetLayoutBinding binds[2]{};
    VkDescriptorBufferInfo infos[2] = {{in.buf, 0, input.size()}, {out.buf, 0, out_size}};
    for (uint32_t i = 0; i < 2; ++i) {
        binds[i].binding = i;
        binds[i].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
        binds[i].descriptorCount = 1;
        binds[i].stageFlags = VK_SHADER_STAGE_COMPUTE_BIT;
    }
    VkDescriptorSetLayoutCreateInfo dslci{};
    dslci.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    dslci.bindingCount = 2;
    dslci.pBindings = binds;
    VkDescriptorSetLayout dsl;
    check(vkCreateDescriptorSetLayout(dev, &dslci, nullptr, &dsl), "vkCreateDescriptorSetLayout");
    VkPipelineLayoutCreateInfo plci{};
    plci.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    plci.setLayoutCount = 1;
    plci.pSetLayouts = &dsl;
    VkPipelineLayout pl;
    check(vkCreatePipelineLayout(dev, &plci, nullptr, &pl), "vkCreatePipelineLayout");
    VkDescriptorPoolSize ps{VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 2};
    VkDescriptorPoolCreateInfo dpci{};
    dpci.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    dpci.maxSets = 1;
    dpci.poolSizeCount = 1;
    dpci.pPoolSizes = &ps;
    VkDescriptorPool dp;
    check(vkCreateDescriptorPool(dev, &dpci, nullptr, &dp), "vkCreateDescriptorPool");
    VkDescriptorSetAllocateInfo dsai{};
    dsai.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    dsai.descriptorPool = dp;
    dsai.descriptorSetCount = 1;
    dsai.pSetLayouts = &dsl;
    VkDescriptorSet ds;
    check(vkAllocateDescriptorSets(dev, &dsai, &ds), "vkAllocateDescriptorSets");
    for (uint32_t i = 0; i < 2; ++i) {
        VkWriteDescriptorSet w{};
        w.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        w.dstSet = ds;
        w.dstBinding = i;
        w.descriptorCount = 1;
        w.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
        w.pBufferInfo = &infos[i];
        vkUpdateDescriptorSets(dev, 1, &w, 0, nullptr);
    }
    VkCommandPoolCreateInfo cpi{};
    cpi.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    cpi.queueFamilyIndex = qf;
    VkCommandPool pool;
    check(vkCreateCommandPool(dev, &cpi, nullptr, &pool), "vkCreateCommandPool");

    for (int k = 4; k + 1 < argc; k += 2) {
        const std::vector<char> spv = read_file(argv[k]);
        std::memset(out.map, 0, out_size);

        VkShaderModuleCreateInfo smci{};
        smci.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
        smci.codeSize = spv.size();
        smci.pCode = reinterpret_cast<const uint32_t*>(spv.data());
        VkShaderModule sm;
        check(vkCreateShaderModule(dev, &smci, nullptr, &sm), "vkCreateShaderModule");
        VkComputePipelineCreateInfo cpci{};
        cpci.sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
        cpci.stage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        cpci.stage.stage = VK_SHADER_STAGE_COMPUTE_BIT;
        cpci.stage.module = sm;
        cpci.stage.pName = "main";
        cpci.layout = pl;
        VkPipeline pipe;
        check(vkCreateComputePipelines(dev, VK_NULL_HANDLE, 1, &cpci, nullptr, &pipe),
              "vkCreateComputePipelines");

        VkCommandBufferAllocateInfo cbai{};
        cbai.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        cbai.commandPool = pool;
        cbai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        cbai.commandBufferCount = 1;
        VkCommandBuffer cb;
        check(vkAllocateCommandBuffers(dev, &cbai, &cb), "vkAllocateCommandBuffers");
        VkCommandBufferBeginInfo cbbi{};
        cbbi.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        check(vkBeginCommandBuffer(cb, &cbbi), "vkBeginCommandBuffer");
        vkCmdBindPipeline(cb, VK_PIPELINE_BIND_POINT_COMPUTE, pipe);
        vkCmdBindDescriptorSets(cb, VK_PIPELINE_BIND_POINT_COMPUTE, pl, 0, 1, &ds, 0, nullptr);
        vkCmdDispatch(cb, groups, 1, 1);
        VkMemoryBarrier mb{};
        mb.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER;
        mb.srcAccessMask = VK_ACCESS_SHADER_WRITE_BIT;
        mb.dstAccessMask = VK_ACCESS_HOST_READ_BIT;
        vkCmdPipelineBarrier(cb, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, VK_PIPELINE_STAGE_HOST_BIT,
                             0, 1, &mb, 0, nullptr, 0, nullptr);
        check(vkEndCommandBuffer(cb), "vkEndCommandBuffer");
        VkSubmitInfo si{};
        si.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        si.commandBufferCount = 1;
        si.pCommandBuffers = &cb;
        check(vkQueueSubmit(queue, 1, &si, VK_NULL_HANDLE), "vkQueueSubmit");
        check(vkQueueWaitIdle(queue), "vkQueueWaitIdle");

        std::ofstream f(argv[k + 1], std::ios::binary);
        f.write(static_cast<const char*>(out.map), static_cast<std::streamsize>(out_size));
        if (!f) {
            std::fprintf(stderr, "cannot write %s\n", argv[k + 1]);
            return 1;
        }
        vkFreeCommandBuffers(dev, pool, 1, &cb);
        vkDestroyPipeline(dev, pipe, nullptr);
        vkDestroyShaderModule(dev, sm, nullptr);
    }
    // the process exits right after; the driver reclaims the rest
    return 0;
}
