module;

#include <Common/GameVK.Common.h>

module GameVK.Engine03:Self;

import GameVK.Common;
import GameVK.Window;

namespace GameVK
{
	WindowHandler& Vulkan03Engine_Self::GetWindow()
	{
		return this->window_handler;
	}

	FrameData& Vulkan03Engine_Self::GetCurrentFrame()
	{
		return frames[this->frame_number % GameVK::FRAME_OVERLAP];
	}

	SwapImageData& Vulkan03Engine_Self::GetCurrentSwapImageData()
	{
		return swap_image_datas[frame_number % swap_image_count];
	}
}
