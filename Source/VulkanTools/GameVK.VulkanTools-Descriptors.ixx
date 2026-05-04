module;

#include <Common/GameVK.Common.h>

export module GameVK.VulkanTools:Descriptors;

import GameVK.Common;

export namespace GameVK::Descriptors
{
    class DescriptorLayoutBuilder
    {
    public:
        void AddBinding(u32 binding, vk::DescriptorType desc_type);
        void Clear();
        vk::DescriptorSetLayout Build(
            vk::Device device,
            vk::ShaderStageFlags shader_stages,
            void* p_next = nullptr,
            vk::DescriptorSetLayoutCreateFlags flags = {});

    private:
        std::vector<vk::DescriptorSetLayoutBinding> bindings;
    };

    class DescriptorAllocator
    {
    public:
        struct PoolSizeRatio {
            vk::DescriptorType desc_type;
            f32 ratio;
        };

        void InitPool(vk::Device device, u32 max_sets, std::span<PoolSizeRatio> pool_ratios);
        void ClearDescriptors(vk::Device device);
        void DestroyPool(vk::Device device);

        vk::DescriptorSet Allocate(vk::Device device, vk::DescriptorSetLayout layout);

    private:
        vk::DescriptorPool descriptor_pool;
    };
}
