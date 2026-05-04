module;

#include <Common/GameVK.Common.h>

module GameVK.VulkanTools:Initializers;

import GameVK.Common;

namespace GameVK::Initializer
{
	vk::CommandPoolCreateInfo CommandPoolCreateInfo(
		u32 queue_famity_index,
		vk::CommandPoolCreateFlags flags
	) 
	{
		return vk::CommandPoolCreateInfo{}
			.setQueueFamilyIndex(queue_famity_index)
			.setFlags(flags);
	}

	vk::CommandBufferAllocateInfo CommandBufferAllocateInfo(
		vk::CommandPool pool, 
		u32 buffer_count
	)
	{
		return vk::CommandBufferAllocateInfo{}
			.setCommandBufferCount(buffer_count)
			.setCommandPool(pool)
			.setLevel(vk::CommandBufferLevel::ePrimary);
	}

	vk::SemaphoreCreateInfo SemaphoreCreateInfo(
		vk::SemaphoreCreateFlags flags
	)
	{
		return vk::SemaphoreCreateInfo{}
			.setFlags(flags);
	}

	vk::FenceCreateInfo FenceCreateInfo(
		vk::FenceCreateFlagBits flags
	)
	{
		return vk::FenceCreateInfo{}
			.setFlags(flags);
	}

	vk::CommandBufferBeginInfo CommandBufferBeginInfo(
		vk::CommandBufferInheritanceInfo* inheritance_info, 
		vk::CommandBufferUsageFlags usage_flags
	)
	{
		return vk::CommandBufferBeginInfo{}
			.setPInheritanceInfo(inheritance_info)
			.setFlags(usage_flags);
	}

	vk::ImageSubresourceRange ImageSubresourceRange(
		vk::ImageAspectFlags aspect_flags
	)
	{
		return vk::ImageSubresourceRange{}
			.setAspectMask(aspect_flags)
			.setBaseMipLevel(0)
			.setLevelCount(vk::RemainingMipLevels)
			.setBaseArrayLayer(0)
			.setLayerCount(vk::RemainingArrayLayers);
	}

	vk::SemaphoreSubmitInfo SemaphoreSubmitInfo(
		vk::PipelineStageFlags2 stage_flags, 
		vk::Semaphore semaphore
	)
	{
		return vk::SemaphoreSubmitInfo{}
			.setStageMask(stage_flags)
			.setSemaphore(semaphore)
			.setDeviceIndex(0)
			.setValue(1);
	}

	vk::CommandBufferSubmitInfo CommandBufferSubmitInfo(
		vk::CommandBuffer command_buffer
	)
	{
		return vk::CommandBufferSubmitInfo{}
			.setCommandBuffer(command_buffer)
			.setDeviceMask(0);
	}

	vk::SubmitInfo2 SubmitInfo2(
		vk::CommandBufferSubmitInfo& command_submit_info, 
		vk::SemaphoreSubmitInfo& wait_semaphore_submit_info, 
		vk::SemaphoreSubmitInfo& signale_semaphore_submit_info
	)
	{
		return vk::SubmitInfo2{}
			.setCommandBufferInfos(command_submit_info)
			.setWaitSemaphoreInfos(wait_semaphore_submit_info)
			.setSignalSemaphoreInfos(signale_semaphore_submit_info);
	}

	vk::ImageCreateInfo ImageCreateInfo(
		vk::Format image_format, 
		vk::ImageUsageFlags usage_flags, 
		vk::Extent3D image_extent
	)
	{
		return vk::ImageCreateInfo{}
			.setImageType(vk::ImageType::e2D)
			.setFormat(image_format)
			.setExtent(image_extent)
			.setUsage(usage_flags)
			.setMipLevels(1)
			.setArrayLayers(1)
			.setSamples(vk::SampleCountFlagBits::e1)
			.setTiling(vk::ImageTiling::eOptimal);
	}

	vk::ImageViewCreateInfo ImageViewCreateInfo(
		vk::Format view_format, 
		vk::Image viewed_image, 
		vk::ImageAspectFlags aspect_flags
	)
	{
		auto subresource_range = vk::ImageSubresourceRange{}
			.setAspectMask(aspect_flags)
			.setBaseMipLevel(0)
			.setLevelCount(1)
			.setBaseArrayLayer(0)
			.setLayerCount(1);

		return vk::ImageViewCreateInfo{}
			.setFormat(view_format)
			.setImage(viewed_image)
			.setSubresourceRange(subresource_range)
			.setViewType(vk::ImageViewType::e2D);
	}

	vk::RenderingAttachmentInfo RenderingAttachmentInfo(
		vk::ImageView   image_view,
		vk::ClearValue* clear_value,
		vk::ImageLayout image_layout)
	{
		auto info = vk::RenderingAttachmentInfo{}
			.setImageView(image_view)
			.setImageLayout(image_layout)
			.setLoadOp(clear_value ? vk::AttachmentLoadOp::eClear
				: vk::AttachmentLoadOp::eLoad)
			.setStoreOp(vk::AttachmentStoreOp::eStore);

		if (clear_value) info.setClearValue(*clear_value);
		return info;
	}
}
