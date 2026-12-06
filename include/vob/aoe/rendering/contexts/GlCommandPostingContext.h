#pragma once

#include "vob/aoe/rendering/commands/GlCommand.h"

#include <cstdint>
#include <deque>


namespace vob::aoegl
{
	struct GlCommandPostingContext
	{
		std::deque<GlCommand> commands;
		int32_t postedCommandCount = 0;
	};
}
