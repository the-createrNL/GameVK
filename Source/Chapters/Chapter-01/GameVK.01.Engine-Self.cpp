module;

#include <Common/GameVK.Common.h>

module GameVK.Engine01:Self;

import GameVK.Common;
import GameVK.Window;

namespace GameVK
{
	WindowHandler& Vulkan01Engine_Self::GetWindow()
	{
		return this->window_handler;
	}

	FrameData& Vulkan01Engine_Self::GetCurrentFrame()
	{
		return frames[this->frame_number % GameVK::FRAME_OVERLAP];
	}
}
