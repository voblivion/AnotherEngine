#pragma once

#include "vob/aoe/rendering/commands/GlCommand.h"

#include <vector>


namespace vob::aoegl
{
	struct GlCommandResultsContext
	{
		std::vector<GlCommandResult> results;
	};
}
