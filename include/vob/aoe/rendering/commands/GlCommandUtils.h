#pragma once

#include <vob/aoe/rendering/GpuInfo.h>
#include <vob/aoe/rendering/GraphicTypes.h>
#include <vob/aoe/rendering/commands/GlCommand.h>

#include <cstdint>
#include <span>


namespace vob::aoegl
{
	enum class GlCommandStatus
	{
		Done,
		Pending
	};

	GlCommandStatus executeGlCommand(
		GlCommand const& a_command,
		GpuInfo const& a_gpuInfo,
		std::span<GraphicId const> a_results,
		int32_t& io_step,
		GraphicId& io_result);
}
