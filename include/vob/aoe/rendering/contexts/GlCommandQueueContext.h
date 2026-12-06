#pragma once

#include "vob/aoe/rendering/GraphicTypes.h"
#include "vob/aoe/rendering/commands/GlCommand.h"

#include <deque>
#include <vector>


namespace vob::aoegl
{
	struct GlCommandQueueContext
	{
		std::deque<GlCommand> commands;
		std::vector<GraphicId> results;
		std::vector<GraphicId> newResults;
	};
}
