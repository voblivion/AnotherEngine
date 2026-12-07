#include <vob/aoe/rendering/ProgramUtils.h>

#include <vob/aoe/debug/Check.h>
#include <vob/aoe/rendering/MaterialParamsLayout.h>

#include <vob/misc/std/ignorable_assert.h>

#include <filesystem>
#include <optional>
#include <span>

#define AOEGL_DEBUG 1
#if !defined(NDEBUG) || defined(AOEGL_DEBUG)
#include <iomanip>
#include <iostream>
#include <vector>
#endif

#ifndef VOB_AOEGL_SHADER_DIR
#define VOB_AOEGL_SHADER_DIR "data/shaders/"
#endif


namespace vob::aoegl
{
#if !defined(NDEBUG) || defined(AOEGL_DEBUG)
	void debugPrintSource(std::string_view a_source)
	{
		auto i = 0;
		while (!a_source.empty())
		{
			auto const pos = a_source.find('\n');
			std::cout << std::setw(3) << (i++) << ' ' << a_source.substr(0, pos) << '\n';
			a_source = a_source.substr(pos + 1);
		}
		std::cout.flush();
	}
#endif

	bool tryExportCoreShaders()
	{
#if defined(VOB_AOEGL_SHADER_EXPORTER) && defined(VOB_AOEGL_SHADER_SOURCE_DIR)
		auto const exporter = std::filesystem::path{VOB_AOEGL_SHADER_EXPORTER}.make_preferred();
		auto const sourceDir = std::filesystem::path{VOB_AOEGL_SHADER_SOURCE_DIR}.make_preferred();
		auto const destinationDir = std::filesystem::path{VOB_AOEGL_SHADER_DIR "core"}.make_preferred();

		auto command = std::string{'"'};
		command += '"' + exporter.string() + "\" \"" + sourceDir.string() + "\" \"" + destinationDir.string() + '"';
		command += '"';

		auto const result = std::system(command.c_str());
		return VOB_AOE_CHECK_LOG(result == 0, "Core shader export failed ({}).", result);
#else
		return false;
#endif
	}

	GraphicId createShader(GraphicEnum a_shaderType, std::string_view a_shaderSource)
	{
		auto const shaderId = glCreateShader(a_shaderType);
		auto const shaderSourceCStr = a_shaderSource.data();
		auto const shaderSourceSize = static_cast<GraphicInt>(a_shaderSource.size());

		glShaderSource(shaderId, 1, &shaderSourceCStr, &shaderSourceSize);
		glCompileShader(shaderId);
		GraphicInt compilationStatus;
		glGetShaderiv(shaderId, GL_COMPILE_STATUS, &compilationStatus);
		if (compilationStatus != GL_TRUE)
		{
#if !defined(NDEBUG) || defined(AOEGL_DEBUG)
			GraphicInt errorLogLength;
			glGetShaderiv(shaderId, GL_INFO_LOG_LENGTH, &errorLogLength);
			std::vector<char> rawErrorLog;
			rawErrorLog.resize(errorLogLength);
			glGetShaderInfoLog(shaderId, errorLogLength, &errorLogLength, rawErrorLog.data());
			std::string_view errorLog{rawErrorLog.data(), rawErrorLog.size()};
			std::cerr << errorLog << std::endl;
			debugPrintSource(a_shaderSource);
			std::cerr << errorLog << std::endl;
#endif
			ignorable_assert(false && "Shader compilation failed.");
			glDeleteShader(shaderId);
			return k_invalidId;
		}

		return shaderId;
	}

	namespace
	{
		void setDefines(std::string& a_source, std::span<std::string const> a_defines)
		{
			if (a_defines.empty())
			{
				return;
			}

			auto definesSourceSize = size_t{0};
			for (auto const& define : a_defines)
			{
				definesSourceSize += std::char_traits<char>::length("#define ") + define.size() + 1;
			}
			a_source.reserve(a_source.size() + definesSourceSize);

			std::string definesSource;
			definesSource.reserve(definesSourceSize);
			for (auto const& define : a_defines)
			{
				definesSource += "#define ";
				definesSource += define;
				definesSource += "\n";
			}

			auto const versionBegin = a_source.find("#version");
			auto const versionEnd = a_source.find("\n", versionBegin);
			a_source.insert(versionEnd + 1, definesSource);
		}

		ProgramSources composeComputeProgramSources(std::string a_computeShaderSource)
		{
			auto programSources = ProgramSources{};
			programSources.stages.push_back({GL_COMPUTE_SHADER, std::move(a_computeShaderSource)});
			return programSources;
		}

		ProgramSources composeGraphicsProgramSources(
			std::string a_vertexShaderSource, std::string a_fragmentShaderSource)
		{
			auto programSources = ProgramSources{};
			programSources.stages.push_back({GL_VERTEX_SHADER, std::move(a_vertexShaderSource)});
			programSources.stages.push_back({GL_FRAGMENT_SHADER, std::move(a_fragmentShaderSource)});
			return programSources;
		}

		ProgramSources composeGeometryProgramSources(
			CoreShaderSources const& a_coreShaderSources,
			std::string_view a_fragmentShaderSource,
			ModelType a_modelType,
			bool a_useShading,
			bool a_useUv,
			bool a_useNormal,
			std::span<std::string const> a_extraDefines)
		{
			std::vector<std::string> defines{a_extraDefines.begin(), a_extraDefines.end()};
			switch (a_modelType)
			{
			case ModelType::Rigged:
				defines.emplace_back("USE_RIG 1");
				break;
			case ModelType::Instanced:
				defines.emplace_back("USE_INSTANCING 1");
				break;
			default:
				break;
			}
			if (a_useShading)
			{
				defines.emplace_back("USE_SHADING 1");
			}
			if (a_useUv)
			{
				defines.emplace_back("USE_UV 1");
			}
			if (a_useNormal)
			{
				defines.emplace_back("USE_NORMAL 1");
			}

			auto vertexShaderSource = a_coreShaderSources.geometryVertexShader->source;
			setDefines(vertexShaderSource, defines);

			auto fragmentShaderSource = std::string{a_fragmentShaderSource};
			setDefines(fragmentShaderSource, defines);
			return composeGraphicsProgramSources(std::move(vertexShaderSource), std::move(fragmentShaderSource));
		}

		ProgramSources composeAlphaMaskedGeometryProgramSources(
			CoreShaderSources const& a_coreShaderSources,
			std::string_view a_shellSource,
			std::string_view a_partialSource,
			std::span<std::string const> a_defines,
			MaterialParamsLayout const& a_paramsLayout,
			ModelType a_modelType,
			bool a_useNormal)
		{
			auto fragmentShaderSource = std::string{a_shellSource};
			fragmentShaderSource += '\n';
			fragmentShaderSource += generateMaterialParamsBlockSource(a_paramsLayout);
			fragmentShaderSource += '\n';
			fragmentShaderSource += a_partialSource;

			auto defines = std::vector<std::string>{a_defines.begin(), a_defines.end()};
			defines.emplace_back("USE_ALPHA_MASK 1");

			return composeGeometryProgramSources(
				a_coreShaderSources,
				fragmentShaderSource,
				a_modelType,
				false /* use shading */,
				true /* use uv */,
				a_useNormal,
				defines);
		}

		std::string appendPartial(std::string a_source, std::string_view a_partialSource)
		{
			a_source += '\n';
			a_source += a_partialSource;
			return a_source;
		}
	}

	ProgramSources composeLightClusteringProgramSources(CoreShaderSources const& a_coreShaderSources)
	{
		return composeComputeProgramSources(a_coreShaderSources.lightClusteringShader->source);
	}

	ProgramSources composeShadingProgramSources(
		CoreShaderSources const& a_coreShaderSources,
		std::string_view a_partialSource,
		std::span<std::string const> a_defines,
		MaterialParamsLayout const& a_paramsLayout,
		ShadingPass a_shadingPass,
		ModelType a_modelType,
		bool a_isAlphaMasked)
	{
		auto const& shellSource = [&a_coreShaderSources, a_shadingPass]() -> std::string const&
		{
			switch (a_shadingPass)
			{
			case ShadingPass::Opaque:
				return a_coreShaderSources.opaqueShell->source;
			default:
				ignorable_assert(false && "No shell for this shading pass yet.");
				return a_coreShaderSources.opaqueShell->source;
			}
		}();

		auto fragmentShaderSource = shellSource;
		fragmentShaderSource += '\n';
		fragmentShaderSource += generateMaterialParamsBlockSource(a_paramsLayout);
		fragmentShaderSource += '\n';
		fragmentShaderSource += a_partialSource;

		auto defines = std::vector<std::string>{a_defines.begin(), a_defines.end()};
		if (a_isAlphaMasked)
		{
			defines.emplace_back("USE_ALPHA_MASK 1");
		}

		return composeGeometryProgramSources(
			a_coreShaderSources,
			fragmentShaderSource,
			a_modelType,
			true /* use shading */,
			true /* use uv */,
			false /* use normal */,
			defines);
	}

	ProgramSources composeDepthProgramSources(CoreShaderSources const& a_coreShaderSources, ModelType a_modelType)
	{
		return composeGeometryProgramSources(
			a_coreShaderSources,
			a_coreShaderSources.depthShell->source,
			a_modelType,
			false /* use shading */,
			false /* use uv */,
			true /* use normal */,
			{} /* extra defines */);
	}

	ProgramSources composeAlphaMaskedDepthProgramSources(
		CoreShaderSources const& a_coreShaderSources,
		std::string_view a_partialSource,
		std::span<std::string const> a_defines,
		MaterialParamsLayout const& a_paramsLayout,
		ModelType a_modelType)
	{
		return composeAlphaMaskedGeometryProgramSources(
			a_coreShaderSources,
			a_coreShaderSources.depthShell->source,
			a_partialSource,
			a_defines,
			a_paramsLayout,
			a_modelType,
			true /* use normal */);
	}

	ProgramSources composeShadowMapProgramSources(CoreShaderSources const& a_coreShaderSources, ModelType a_modelType)
	{
		return composeGeometryProgramSources(
			a_coreShaderSources,
			a_coreShaderSources.shadowMapShell->source,
			a_modelType,
			false /* use shading */,
			false /* use uv */,
			false /* use normal */,
			{} /* extra defines */);
	}

	ProgramSources composeAlphaMaskedShadowMapProgramSources(
		CoreShaderSources const& a_coreShaderSources,
		std::string_view a_partialSource,
		std::span<std::string const> a_defines,
		MaterialParamsLayout const& a_paramsLayout,
		ModelType a_modelType)
	{
		return composeAlphaMaskedGeometryProgramSources(
			a_coreShaderSources,
			a_coreShaderSources.shadowMapShell->source,
			a_partialSource,
			a_defines,
			a_paramsLayout,
			a_modelType,
			false /* use normal */);
	}

	ProgramSources composeQuadProgramSources(
		CoreShaderSources const& a_coreShaderSources, std::string_view a_fragmentShaderSource)
	{
		return composeGraphicsProgramSources(
			a_coreShaderSources.quadVertexShader->source, std::string{a_fragmentShaderSource});
	}

	ProgramSources composeSsaoDepthProgramSources(CoreShaderSources const& a_coreShaderSources)
	{
		return composeQuadProgramSources(a_coreShaderSources, a_coreShaderSources.ssaoDepthFragmentShader->source);
	}

	ProgramSources composeSsaoProgramSources(CoreShaderSources const& a_coreShaderSources)
	{
		return composeQuadProgramSources(a_coreShaderSources, a_coreShaderSources.ssaoFragmentShader->source);
	}

	ProgramSources composeSsaoBlurProgramSources(CoreShaderSources const& a_coreShaderSources)
	{
		return composeQuadProgramSources(a_coreShaderSources, a_coreShaderSources.ssaoBlurFragmentShader->source);
	}

	ProgramSources composeSsrProgramSources(
		CoreShaderSources const& a_coreShaderSources, std::string_view a_skyPartialSource)
	{
		return composeQuadProgramSources(
			a_coreShaderSources, appendPartial(a_coreShaderSources.ssrFragmentShader->source, a_skyPartialSource));
	}

	ProgramSources composeHiZReduceProgramSources(CoreShaderSources const& a_coreShaderSources)
	{
		return composeQuadProgramSources(a_coreShaderSources, a_coreShaderSources.hizReduce->source);
	}

	ProgramSources composeSsrPrefilterProgramSources(CoreShaderSources const& a_coreShaderSources)
	{
		return composeQuadProgramSources(a_coreShaderSources, a_coreShaderSources.ssrPrefilter->source);
	}

	ProgramSources composeSsrDownsampleProgramSources(CoreShaderSources const& a_coreShaderSources)
	{
		return composeQuadProgramSources(a_coreShaderSources, a_coreShaderSources.ssrDownsample->source);
	}

	ProgramSources composeSkyProgramSources(
		CoreShaderSources const& a_coreShaderSources, std::string_view a_skyPartialSource)
	{
		return composeQuadProgramSources(
			a_coreShaderSources, appendPartial(a_coreShaderSources.skyShell->source, a_skyPartialSource));
	}

	ProgramSources composeSkyIrradianceProgramSources(
		CoreShaderSources const& a_coreShaderSources, std::string_view a_skyPartialSource)
	{
		return composeComputeProgramSources(
			appendPartial(a_coreShaderSources.skyIrradianceShader->source, a_skyPartialSource));
	}

	ProgramSources composeOpaqueCompositionProgramSources(CoreShaderSources const& a_coreShaderSources)
	{
		return composeQuadProgramSources(
			a_coreShaderSources, a_coreShaderSources.opaqueCompositionFragmentShader->source);
	}

	ProgramSources composeDebugProgramSources(CoreShaderSources const& a_coreShaderSources)
	{
		return composeQuadProgramSources(a_coreShaderSources, a_coreShaderSources.debugFragmentShader->source);
	}

	ProgramSources composeDebugGeometryProgramSources(CoreShaderSources const& a_coreShaderSources)
	{
		return composeGraphicsProgramSources(
			a_coreShaderSources.debugGeometryVertexShader->source,
			a_coreShaderSources.debugGeometryFragmentShader->source);
	}

	GraphicId createProgram(ProgramSources const& a_programSources, GraphicId a_optionalProgramId)
	{
		auto shaderIds = std::vector<GraphicId>{};
		shaderIds.reserve(a_programSources.stages.size());
		for (auto const& stage : a_programSources.stages)
		{
			auto const shaderId = createShader(stage.type, stage.source);
			if (shaderId == k_invalidId)
			{
				for (auto const createdShaderId : shaderIds)
				{
					glDeleteShader(createdShaderId);
				}
				return k_invalidId;
			}
			shaderIds.push_back(shaderId);
		}

		auto const programId = a_optionalProgramId != k_invalidId ? a_optionalProgramId : glCreateProgram();
		for (auto const shaderId : shaderIds)
		{
			glAttachShader(programId, shaderId);
		}
		glLinkProgram(programId);
		for (auto const shaderId : shaderIds)
		{
			glDetachShader(programId, shaderId);
			glDeleteShader(shaderId);
		}

		GraphicInt linkStatus;
		glGetProgramiv(programId, GL_LINK_STATUS, &linkStatus);
		if (linkStatus != GL_TRUE)
		{
#if !defined(NDEBUG) || defined(AOEGL_DEBUG)
			GraphicInt errorLogLength;
			glGetProgramiv(programId, GL_INFO_LOG_LENGTH, &errorLogLength);
			std::vector<char> rawErrorLog;
			rawErrorLog.resize(errorLogLength);
			glGetProgramInfoLog(programId, errorLogLength, &errorLogLength, rawErrorLog.data());
			std::string_view errorLog{rawErrorLog.data(), rawErrorLog.size()};
			std::cerr << errorLog << std::endl;
#endif
			ignorable_assert(false && "Program linking failed.");
			glDeleteProgram(programId);
			return k_invalidId;
		}

		return programId;
	}

	GraphicId createProgram(
		std::string_view a_vertexShaderSource, std::string_view a_fragmentShaderSource, GraphicId a_optionalProgramId)
	{
		return createProgram(
			composeGraphicsProgramSources(std::string{a_vertexShaderSource}, std::string{a_fragmentShaderSource}),
			a_optionalProgramId);
	}

	GraphicId createLightClusteringProgram(CoreShaderSources const& a_coreShaderSources, GraphicId a_optionalProgramId)
	{
		return createProgram(composeLightClusteringProgramSources(a_coreShaderSources), a_optionalProgramId);
	}

	GraphicId createShadingProgram(
		CoreShaderSources const& a_coreShaderSources,
		std::string_view a_partialSource,
		std::span<std::string const> a_defines,
		MaterialParamsLayout const& a_paramsLayout,
		ShadingPass a_shadingPass,
		ModelType a_modelType,
		bool a_isAlphaMasked,
		GraphicId a_optionalProgramId)
	{
		return createProgram(
			composeShadingProgramSources(
				a_coreShaderSources,
				a_partialSource,
				a_defines,
				a_paramsLayout,
				a_shadingPass,
				a_modelType,
				a_isAlphaMasked),
			a_optionalProgramId);
	}

	GraphicId createDepthProgram(
		CoreShaderSources const& a_coreShaderSources, ModelType a_modelType, GraphicId a_optionalProgramId)
	{
		return createProgram(composeDepthProgramSources(a_coreShaderSources, a_modelType), a_optionalProgramId);
	}

	GraphicId createAlphaMaskedDepthProgram(
		CoreShaderSources const& a_coreShaderSources,
		std::string_view a_partialSource,
		std::span<std::string const> a_defines,
		MaterialParamsLayout const& a_paramsLayout,
		ModelType a_modelType,
		GraphicId a_optionalProgramId)
	{
		return createProgram(
			composeAlphaMaskedDepthProgramSources(
				a_coreShaderSources, a_partialSource, a_defines, a_paramsLayout, a_modelType),
			a_optionalProgramId);
	}

	GraphicId createShadowMapProgram(
		CoreShaderSources const& a_coreShaderSources, ModelType a_modelType, GraphicId a_optionalProgramId)
	{
		return createProgram(composeShadowMapProgramSources(a_coreShaderSources, a_modelType), a_optionalProgramId);
	}

	GraphicId createAlphaMaskedShadowMapProgram(
		CoreShaderSources const& a_coreShaderSources,
		std::string_view a_partialSource,
		std::span<std::string const> a_defines,
		MaterialParamsLayout const& a_paramsLayout,
		ModelType a_modelType,
		GraphicId a_optionalProgramId)
	{
		return createProgram(
			composeAlphaMaskedShadowMapProgramSources(
				a_coreShaderSources, a_partialSource, a_defines, a_paramsLayout, a_modelType),
			a_optionalProgramId);
	}

	GraphicId createQuadProgram(
		CoreShaderSources const& a_coreShaderSources,
		std::string_view a_fragmentShaderSource,
		GraphicId a_optionalProgramId)
	{
		return createProgram(
			composeQuadProgramSources(a_coreShaderSources, a_fragmentShaderSource), a_optionalProgramId);
	}

	GraphicId createSsaoDepthProgram(CoreShaderSources const& a_coreShaderSources, GraphicId a_optionalProgramId)
	{
		return createProgram(composeSsaoDepthProgramSources(a_coreShaderSources), a_optionalProgramId);
	}

	GraphicId createSsaoProgram(CoreShaderSources const& a_coreShaderSources, GraphicId a_optionalProgramId)
	{
		return createProgram(composeSsaoProgramSources(a_coreShaderSources), a_optionalProgramId);
	}

	GraphicId createSsaoBlurProgram(CoreShaderSources const& a_coreShaderSources, GraphicId a_optionalProgramId)
	{
		return createProgram(composeSsaoBlurProgramSources(a_coreShaderSources), a_optionalProgramId);
	}

	GraphicId createSkyProgram(
		CoreShaderSources const& a_coreShaderSources,
		std::string_view a_skyPartialSource,
		GraphicId a_optionalProgramId)
	{
		return createProgram(composeSkyProgramSources(a_coreShaderSources, a_skyPartialSource), a_optionalProgramId);
	}

	GraphicId createSkyIrradianceProgram(
		CoreShaderSources const& a_coreShaderSources,
		std::string_view a_skyPartialSource,
		GraphicId a_optionalProgramId)
	{
		return createProgram(
			composeSkyIrradianceProgramSources(a_coreShaderSources, a_skyPartialSource), a_optionalProgramId);
	}

	GraphicId createSsrProgram(
		CoreShaderSources const& a_coreShaderSources,
		std::string_view a_skyPartialSource,
		GraphicId a_optionalProgramId)
	{
		return createProgram(composeSsrProgramSources(a_coreShaderSources, a_skyPartialSource), a_optionalProgramId);
	}

	GraphicId createHiZReduceProgram(CoreShaderSources const& a_coreShaderSources, GraphicId a_optionalProgramId)
	{
		return createProgram(composeHiZReduceProgramSources(a_coreShaderSources), a_optionalProgramId);
	}

	GraphicId createSsrPrefilterProgram(CoreShaderSources const& a_coreShaderSources, GraphicId a_optionalProgramId)
	{
		return createProgram(composeSsrPrefilterProgramSources(a_coreShaderSources), a_optionalProgramId);
	}

	GraphicId createSsrDownsampleProgram(CoreShaderSources const& a_coreShaderSources, GraphicId a_optionalProgramId)
	{
		return createProgram(composeSsrDownsampleProgramSources(a_coreShaderSources), a_optionalProgramId);
	}

	GraphicId createOpaqueCompositionProgram(
		CoreShaderSources const& a_coreShaderSources, GraphicId a_optionalProgramId)
	{
		return createProgram(composeOpaqueCompositionProgramSources(a_coreShaderSources), a_optionalProgramId);
	}

	GraphicId createDebugProgram(CoreShaderSources const& a_coreShaderSources, GraphicId a_optionalProgramId)
	{
		return createProgram(composeDebugProgramSources(a_coreShaderSources), a_optionalProgramId);
	}

	GraphicId createDebugGeometryProgram(CoreShaderSources const& a_coreShaderSources, GraphicId a_optionalProgramId)
	{
		return createProgram(composeDebugGeometryProgramSources(a_coreShaderSources), a_optionalProgramId);
	}
}
