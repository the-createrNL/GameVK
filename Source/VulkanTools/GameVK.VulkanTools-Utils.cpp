module;

#include <Common/GameVK.Common.h>

module GameVK.VulkanTools:Utils;

import GameVK.Common;
import :Initializers;
import :Types;

namespace GameVK::Utils
{
	void TransitionImage(
		vk::CommandBuffer	command_buffer,
		vk::Image			image,
		vk::ImageLayout		current_layout,
		vk::ImageLayout		new_layout
	)
	{
		vk::ImageAspectFlags aspect_flags = (new_layout == vk::ImageLayout::eDepthAttachmentOptimal) ?
			vk::ImageAspectFlagBits::eDepth : vk::ImageAspectFlagBits::eColor;

		auto image_memory_barrier = vk::ImageMemoryBarrier2{}
			.setSrcStageMask(vk::PipelineStageFlagBits2::eAllCommands)
			.setSrcAccessMask(vk::AccessFlagBits2::eMemoryWrite)
			.setDstStageMask(vk::PipelineStageFlagBits2::eAllCommands)
			.setDstAccessMask(vk::AccessFlagBits2::eMemoryWrite | vk::AccessFlagBits2::eMemoryRead)
			.setOldLayout(current_layout)
			.setNewLayout(new_layout)
			.setSubresourceRange(Initializer::ImageSubresourceRange(aspect_flags))
			.setImage(image);

		std::vector<vk::ImageMemoryBarrier2> memory_barriers = {
			image_memory_barrier
		};

		auto dependency_info = vk::DependencyInfo{}
			.setImageMemoryBarrierCount(1)
			.setImageMemoryBarriers(memory_barriers);

		command_buffer.pipelineBarrier2(dependency_info);
	}

	void BlitImageToImage(
		vk::CommandBuffer	command_buffer,
		vk::Image			source,
		vk::Image			destination,
		vk::Extent2D		source_extent,
		vk::Extent2D		destination_extent,
		vk::Filter			filter
	)
	{
		auto offset_begin = vk::Offset3D{}
			.setX(0)
			.setY(0)
			.setZ(0);

		auto source_offset_end = vk::Offset3D{}
			.setX(static_cast<i32>(source_extent.width))
			.setY(static_cast<i32>(source_extent.height))
			.setZ(1);

		auto destination_offset_end = vk::Offset3D{}
			.setX(static_cast<i32>(destination_extent.width))
			.setY(static_cast<i32>(destination_extent.height))
			.setZ(1);

		auto subresource_layers = vk::ImageSubresourceLayers{}
			.setAspectMask(vk::ImageAspectFlagBits::eColor)
			.setMipLevel(0)
			.setBaseArrayLayer(0)
			.setLayerCount(1);

		auto image_blit = vk::ImageBlit2{}
			.setSrcOffsets({ offset_begin, source_offset_end })
			.setSrcSubresource(subresource_layers)
			.setDstOffsets({ offset_begin, destination_offset_end })
			.setDstSubresource(subresource_layers);

		auto blit_op_info = vk::BlitImageInfo2{}
			.setSrcImage(source)
			.setSrcImageLayout(vk::ImageLayout::eTransferSrcOptimal)
			.setDstImage(destination)
			.setDstImageLayout(vk::ImageLayout::eTransferDstOptimal)
			.setFilter(filter)
			.setRegions(image_blit);

		command_buffer.blitImage2(blit_op_info);
	}

	GameVK::Blob LoadFile(std::string path)
	{
		GameVK::Blob res = {};
		res.adress = SDL_LoadFile(path.c_str(), &res.byte_size);

		if (res.adress == nullptr || res.byte_size == 0)
		{
			spdlog::error("failed to lead file: {}", path);
		}

		return res;
	}
	
	vk::ShaderModule LoadShaderModule(vk::Device device, std::string path)
	{
		std::ifstream stream_file;
		stream_file.open(path, std::ios::ate | std::ios::binary);

		if (!stream_file.is_open()) 
			spdlog::error("failed to open file: {}", path);

		size_t file_size = static_cast<size_t>(stream_file.tellg());

		if (file_size % sizeof(u32) != 0)
			spdlog::warn("size of {} is not a multiple of size of u32!", path);

		std::vector<u32> buffer(file_size / sizeof(u32));

		stream_file.seekg(0);

		stream_file.read(reinterpret_cast<char*>(buffer.data()), file_size);

		stream_file.close();

		auto create_info = vk::ShaderModuleCreateInfo{}.setCode(buffer);

		return device.createShaderModule(create_info);
	}
}
