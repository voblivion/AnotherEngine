#pragma once

#include "vob/aoe/rendering/GraphicTypes.h"

#include <cstdint>


namespace vob::aoegl
{
	struct GlCommandExecutionStateContext
	{
		int32_t frontStep = 0;
		GraphicId frontResult = k_invalidId;
	};
}
