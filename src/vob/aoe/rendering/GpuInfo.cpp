#include <vob/aoe/rendering/GpuInfo.h>

#include <GL/glew.h>


namespace vob::aoegl
{
	GpuInfo queryGpuInfo()
	{
		auto gpuInfo = GpuInfo{};
		glGetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY, &gpuInfo.maxAnisotropy);
		gpuInfo.hasParallelShaderCompile = GLEW_KHR_parallel_shader_compile || GLEW_ARB_parallel_shader_compile;
		return gpuInfo;
	}
}
