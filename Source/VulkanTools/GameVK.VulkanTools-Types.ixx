module;

#include <Common/GameVK.Common.h>

export module GameVK.VulkanTools:Types;

import GameVK.Common;

export namespace GameVK
{
	struct Blob
	{
		void* adress;
		size_t byte_size;
	};

	class DeletionQueue
	{
	public:
		void PushFunction(std::function<void()>&& in_func);
		void ExecuteAll();
		void Flush();
		void ExecuteAllAndFlush();
		
	private:
		std::deque<std::function<void()>> deletors;
	};

	struct AllocatedImage
	{
		vk::Image		image;
		vk::ImageView	view;
		vk::Extent3D	extent;
		vk::Format		format;
		vma::Allocation	allocation;
	};

	struct FrameData
	{
		vk::CommandPool		command_pool;
		vk::CommandBuffer	main_command_buffer;
		vk::Semaphore		swap_semaphore;
		//vk::Semaphore		render_semaphore;
		vk::Fence			render_fence;

		DeletionQueue deletion_queue;
	};

	struct SwapImageData
	{
		vk::Semaphore		cmdbuff_finish_exe_semaphore;
	};

	struct DrawBackgroundParamInfo
	{
		vk::CommandBuffer	&cmdb;
		vk::Image			&curr_swap_image;
		FrameData			&curr_frame;
		SwapImageData		&curr_swapd;
	};

	export struct ComputePushConstants
	{
		f32vec4 data1;
		f32vec4 data2;
		f32vec4 data3;
		f32vec4 data4;
	};

	struct ComputeEffect {
		const char* name;

		vk::Pipeline pipeline;
		vk::PipelineLayout layout;

		ComputePushConstants data;
	};
}
