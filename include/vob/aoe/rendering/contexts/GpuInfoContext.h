#pragma once

#include "vob/aoe/rendering/GpuInfo.h"

#include <functional>


namespace vob::aoegl
{
	struct GpuInfoContext
	{
		std::reference_wrapper<GpuInfo const> gpuInfo;
	};
}
