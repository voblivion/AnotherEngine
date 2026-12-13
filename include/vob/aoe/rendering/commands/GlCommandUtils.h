#pragma once

#include <vob/aoe/rendering/GpuInfo.h>
#include <vob/aoe/rendering/contexts/GlCommandExecutionStateContext.h>


namespace vob::aoegl
{
	enum class GlCommandStatus
	{
		Done,
		InProgress,
		Waiting
	};

	GlCommandStatus executeGlCommand(
		GpuInfo const& a_gpuInfo, GlCommandExecutionStateContext& o_glCommandExecutionStateCtx);
}
