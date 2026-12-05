#pragma once

#include "vob/aoe/rendering/resources/GpuResource.h"


namespace vob::aoegl
{
	struct GpuRenderScenePrograms
	{
		GpuProgram lightClusteringProgram;
		GpuProgram ssaoDepthProgram;
		GpuProgram ssaoProgram;
		GpuProgram ssaoBlurProgram;
		GpuProgram ssrProgram;
		GpuProgram hiZReduceProgram;
		GpuProgram ssrPrefilterProgram;
		GpuProgram ssrDownsampleProgram;
		GpuProgram opaqueCompositionProgram;
		GpuProgram skyBoxProgram;
		GpuProgram skyIrradianceProgram;
		GpuProgram bloomDownsampleProgram;
		GpuProgram bloomUpsampleProgram;
		GpuProgram bloomCombineProgram;
		GpuProgram tonemapProgram;
		GpuProgram aaProgram;
		GpuProgram presentProgram;
		GpuProgram debugProgram;
		GpuProgram debugGeometryProgram;
	};
}
