#pragma once

#include "vob/aoe/rendering/commands/GlCommand.h"

#include <vector>


namespace vob::aoegl
{
	struct GlCommandPostingContext
	{
		std::vector<GlCommand> commands;
		GlCommandId nextCommandId{ 0 };
	};
}
