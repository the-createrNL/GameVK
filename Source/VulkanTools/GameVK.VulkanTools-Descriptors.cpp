module;

#include <Common/GameVK.Common.h>

module GameVK.VulkanTools:Descriptors;

import GameVK.Common;

namespace GameVK::Descriptors
{
    void DescriptorLayoutBuilder::AddBinding(u32 binding, vk::DescriptorType desc_type)
    {
        auto new_binding = vk::DescriptorSetLayoutBinding{}
            .setBinding(binding)
            .setDescriptorType(desc_type)
            .setDescriptorCount(1);

        this->bindings.push_back(new_binding);
    }

    void DescriptorLayoutBuilder::Clear()
    {
        this->bindings.clear();
    }

    vk::DescriptorSetLayout DescriptorLayoutBuilder::Build(
        vk::Device device, 
        vk::ShaderStageFlags shader_stages, 
        void* p_next, 
        vk::DescriptorSetLayoutCreateFlags flags
    )
    {
        for (auto& binding : this->bindings)
        {
            binding.stageFlags |= shader_stages;
        }

        auto create_info = vk::DescriptorSetLayoutCreateInfo{}
            .setBindings(this->bindings)
            .setFlags(flags);

        return device.createDescriptorSetLayout(create_info);
    }
}

namespace GameVK::Descriptors
{
    void DescriptorAllocator::InitPool(vk::Device device, u32 max_sets, std::span<PoolSizeRatio> pool_ratios)
    {
        std::vector<vk::DescriptorPoolSize> pool_sizes;
        for (auto pool_ratio : pool_ratios)
        {
            auto pool_size = vk::DescriptorPoolSize{}
                .setType(pool_ratio.desc_type)
                .setDescriptorCount(static_cast<u32>(pool_ratio.ratio * max_sets));

            pool_sizes.push_back(pool_size);
        }

        auto create_info = vk::DescriptorPoolCreateInfo{}
            .setMaxSets(max_sets)
            .setPoolSizes(pool_sizes);

        this->descriptor_pool = device.createDescriptorPool(create_info);
    }

    void DescriptorAllocator::ClearDescriptors(vk::Device device)
    {
        device.resetDescriptorPool(this->descriptor_pool);
    }

    void DescriptorAllocator::DestroyPool(vk::Device device)
    {
        device.destroyDescriptorPool(this->descriptor_pool);
    }

    vk::DescriptorSet DescriptorAllocator::Allocate(vk::Device device, vk::DescriptorSetLayout layout)
    {
        auto allocate_info = vk::DescriptorSetAllocateInfo{}
            .setDescriptorPool(this->descriptor_pool)
            .setSetLayouts(layout);

        auto descriptor_sets = device.allocateDescriptorSets(allocate_info);
        return descriptor_sets.front();
    }
}
