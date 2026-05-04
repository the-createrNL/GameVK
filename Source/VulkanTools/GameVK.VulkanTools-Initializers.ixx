module;

#include <Common/GameVK.Common.h>

export module GameVK.VulkanTools:Initializers;

import GameVK.Common;

export namespace GameVK::Initializer
{
	vk::CommandPoolCreateInfo CommandPoolCreateInfo(
		u32 queue_famity_index,
		vk::CommandPoolCreateFlags flags
	);

	vk::CommandBufferAllocateInfo CommandBufferAllocateInfo(
		vk::CommandPool pool,
		u32 buffer_count
	);

	vk::SemaphoreCreateInfo SemaphoreCreateInfo(
		vk::SemaphoreCreateFlags flags
	);

	vk::FenceCreateInfo FenceCreateInfo(
		vk::FenceCreateFlagBits flags
	);

	vk::CommandBufferBeginInfo CommandBufferBeginInfo(
		vk::CommandBufferInheritanceInfo* inheritance_info,
		vk::CommandBufferUsageFlags usage_flags
	);

	vk::ImageSubresourceRange ImageSubresourceRange(
		vk::ImageAspectFlags aspect_flags
	);

	vk::SemaphoreSubmitInfo SemaphoreSubmitInfo(
		vk::PipelineStageFlags2 stage_flags,
		vk::Semaphore semaphore
	);

	vk::CommandBufferSubmitInfo CommandBufferSubmitInfo(
		vk::CommandBuffer command_buffer
	);

	vk::SubmitInfo2 SubmitInfo2(
		vk::CommandBufferSubmitInfo& command_submit_info,
		vk::SemaphoreSubmitInfo& wait_semaphore_submit_info,
		vk::SemaphoreSubmitInfo& signale_semaphore_submit_info
	);

	vk::ImageCreateInfo ImageCreateInfo(
		vk::Format image_format,
		vk::ImageUsageFlags usage_flags,
		vk::Extent3D image_extent
	);

	vk::ImageViewCreateInfo ImageViewCreateInfo(
		vk::Format view_format,
		vk::Image viewed_image,
		vk::ImageAspectFlags aspect_flags
	);

	vk::RenderingAttachmentInfo RenderingAttachmentInfo(
		vk::ImageView   image_view,
		vk::ClearValue* clear_value,
		vk::ImageLayout image_layout = vk::ImageLayout::eColorAttachmentOptimal
	);
}
