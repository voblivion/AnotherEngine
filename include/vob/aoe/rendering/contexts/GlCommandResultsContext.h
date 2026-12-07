#pragma once

#include "vob/aoe/rendering/GraphicTypes.h"
#include "vob/aoe/rendering/commands/GlCommand.h"

#include <deque>
#include <optional>


namespace vob::aoegl
{
	struct GlCommandResultsContext
	{
		GlCommandId firstId{ 0 };
		std::deque<std::optional<GraphicId>> results;
	};
}
