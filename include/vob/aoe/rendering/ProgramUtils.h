#pragma once

#include <vob/aoe/api.h>

#include <vob/aoe/rendering/CoreShaderSources.h>
#include <vob/aoe/rendering/GraphicTypes.h>
#include <vob/aoe/rendering/MaterialParamsLayout.h>
#include <vob/aoe/rendering/ProgramCreateInfo.h>
#include <vob/aoe/rendering/ShadingPass.h>

#include <span>
#include <string>
#include <string_view>


namespace vob::aoegl
{
	bool tryExportCoreShaders();

	enum class ModelType
	{
		Static,
		Rigged,
		Instanced
	};

	ProgramCreateInfo makeLightClusteringProgramCreateInfo(CoreShaderSources const& a_coreShaderSources);

	ProgramCreateInfo makeShadingProgramCreateInfo(
		CoreShaderSources const& a_coreShaderSources,
		std::string_view a_partialSource,
		std::span<std::string const> a_defines,
		MaterialParamsLayout const& a_paramsLayout,
		ShadingPass a_shadingPass,
		ModelType a_modelType,
		bool a_isAlphaMasked);

	ProgramCreateInfo makeDepthProgramCreateInfo(CoreShaderSources const& a_coreShaderSources, ModelType a_modelType);

	ProgramCreateInfo makeAlphaMaskedDepthProgramCreateInfo(
		CoreShaderSources const& a_coreShaderSources,
		std::string_view a_partialSource,
		std::span<std::string const> a_defines,
		MaterialParamsLayout const& a_paramsLayout,
		ModelType a_modelType);

	ProgramCreateInfo makeShadowMapProgramCreateInfo(
		CoreShaderSources const& a_coreShaderSources, ModelType a_modelType);

	ProgramCreateInfo makeAlphaMaskedShadowMapProgramCreateInfo(
		CoreShaderSources const& a_coreShaderSources,
		std::string_view a_partialSource,
		std::span<std::string const> a_defines,
		MaterialParamsLayout const& a_paramsLayout,
		ModelType a_modelType);

	ProgramCreateInfo makeQuadProgramCreateInfo(
		CoreShaderSources const& a_coreShaderSources, std::string_view a_fragmentShaderSource);

	ProgramCreateInfo makeSsaoDepthProgramCreateInfo(CoreShaderSources const& a_coreShaderSources);

	ProgramCreateInfo makeSsaoProgramCreateInfo(CoreShaderSources const& a_coreShaderSources);

	ProgramCreateInfo makeSsaoBlurProgramCreateInfo(CoreShaderSources const& a_coreShaderSources);

	ProgramCreateInfo makeSsrProgramCreateInfo(
		CoreShaderSources const& a_coreShaderSources, std::string_view a_skyPartialSource);

	ProgramCreateInfo makeHiZReduceProgramCreateInfo(CoreShaderSources const& a_coreShaderSources);

	ProgramCreateInfo makeSsrPrefilterProgramCreateInfo(CoreShaderSources const& a_coreShaderSources);

	ProgramCreateInfo makeSsrDownsampleProgramCreateInfo(CoreShaderSources const& a_coreShaderSources);

	ProgramCreateInfo makeSkyProgramCreateInfo(
		CoreShaderSources const& a_coreShaderSources, std::string_view a_skyPartialSource);

	ProgramCreateInfo makeSkyIrradianceProgramCreateInfo(
		CoreShaderSources const& a_coreShaderSources, std::string_view a_skyPartialSource);

	ProgramCreateInfo makeOpaqueCompositionProgramCreateInfo(CoreShaderSources const& a_coreShaderSources);

	ProgramCreateInfo makeDebugProgramCreateInfo(CoreShaderSources const& a_coreShaderSources);

	ProgramCreateInfo makeDebugGeometryProgramCreateInfo(CoreShaderSources const& a_coreShaderSources);

	GraphicId createProgram(ProgramCreateInfo const& a_programCreateInfo, GraphicId a_optionalProgramId = k_invalidId);

	GraphicId createProgram(
		std::string_view a_vertexShaderSource,
		std::string_view a_fragmentShaderSource,
		GraphicId optionalProgramId = k_invalidId);

	GraphicId createLightClusteringProgram(
		CoreShaderSources const& a_coreShaderSources, GraphicId a_optionalProgramId = k_invalidId);

	// Appends a material partial to the pass shell; the shell forward-declares what the partial defines.
	GraphicId createShadingProgram(
		CoreShaderSources const& a_coreShaderSources,
		std::string_view a_partialSource,
		std::span<std::string const> a_defines,
		MaterialParamsLayout const& a_paramsLayout,
		ShadingPass a_shadingPass,
		ModelType a_modelType,
		bool a_isAlphaMasked,
		GraphicId a_optionalProgramId = k_invalidId);

	GraphicId createDepthProgram(
		CoreShaderSources const& a_coreShaderSources,
		ModelType a_modelType,
		GraphicId a_optionalProgramId = k_invalidId);

	GraphicId createAlphaMaskedDepthProgram(
		CoreShaderSources const& a_coreShaderSources,
		std::string_view a_partialSource,
		std::span<std::string const> a_defines,
		MaterialParamsLayout const& a_paramsLayout,
		ModelType a_modelType,
		GraphicId a_optionalProgramId = k_invalidId);

	GraphicId createShadowMapProgram(
		CoreShaderSources const& a_coreShaderSources,
		ModelType a_modelType,
		GraphicId a_optionalProgramId = k_invalidId);

	GraphicId createAlphaMaskedShadowMapProgram(
		CoreShaderSources const& a_coreShaderSources,
		std::string_view a_partialSource,
		std::span<std::string const> a_defines,
		MaterialParamsLayout const& a_paramsLayout,
		ModelType a_modelType,
		GraphicId a_optionalProgramId = k_invalidId);

	GraphicId createQuadProgram(
		CoreShaderSources const& a_coreShaderSources,
		std::string_view a_fragmentShaderSource,
		GraphicId a_optionalProgramId = k_invalidId);

	GraphicId createSsaoDepthProgram(
		CoreShaderSources const& a_coreShaderSources, GraphicId a_optionalProgramId = k_invalidId);

	GraphicId createSsaoProgram(
		CoreShaderSources const& a_coreShaderSources, GraphicId a_optionalProgramId = k_invalidId);

	GraphicId createSsaoBlurProgram(
		CoreShaderSources const& a_coreShaderSources, GraphicId a_optionalProgramId = k_invalidId);

	GraphicId createSsrProgram(
		CoreShaderSources const& a_coreShaderSources,
		std::string_view a_skyPartialSource,
		GraphicId a_optionalProgramId = k_invalidId);

	GraphicId createHiZReduceProgram(
		CoreShaderSources const& a_coreShaderSources, GraphicId a_optionalProgramId = k_invalidId);

	GraphicId createSsrPrefilterProgram(
		CoreShaderSources const& a_coreShaderSources, GraphicId a_optionalProgramId = k_invalidId);

	GraphicId createSsrDownsampleProgram(
		CoreShaderSources const& a_coreShaderSources, GraphicId a_optionalProgramId = k_invalidId);

	GraphicId createSkyProgram(
		CoreShaderSources const& a_coreShaderSources,
		std::string_view a_skyPartialSource,
		GraphicId a_optionalProgramId = k_invalidId);

	GraphicId createSkyIrradianceProgram(
		CoreShaderSources const& a_coreShaderSources,
		std::string_view a_skyPartialSource,
		GraphicId a_optionalProgramId = k_invalidId);

	GraphicId createOpaqueCompositionProgram(
		CoreShaderSources const& a_coreShaderSources, GraphicId a_optionalProgramId = k_invalidId);

	GraphicId createDebugProgram(
		CoreShaderSources const& a_coreShaderSources, GraphicId a_optionalProgramId = k_invalidId);

	GraphicId createDebugGeometryProgram(
		CoreShaderSources const& a_coreShaderSources, GraphicId a_optionalProgramId = k_invalidId);
}
