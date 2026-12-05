#pragma once


namespace vob::aoegl
{
	struct GpuInfo
	{
		float maxAnisotropy = 1.0f;
		bool hasParallelShaderCompile = false;
	};

	GpuInfo queryGpuInfo();
}
