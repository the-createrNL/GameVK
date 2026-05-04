module;

#include <Common/GameVK.Common.h>

export module GameVK.VulkanTools:Utils;

import GameVK.Common;
import :Types;

export namespace GameVK::Utils
{
	void TransitionImage(
		vk::CommandBuffer	command_buffer,
		vk::Image			image,
		vk::ImageLayout		current_layout,
		vk::ImageLayout		new_layout
	);

	void BlitImageToImage(
		vk::CommandBuffer	command_buffer,
		vk::Image			source,
		vk::Image			destination,
		vk::Extent2D		source_extent,
		vk::Extent2D		destination_extent,
		vk::Filter			filter = vk::Filter::eLinear
	);

	GameVK::Blob LoadFile(std::string path);

	vk::ShaderModule LoadShaderModule(vk::Device device, std::string path);
}
