#pragma once

#include <vob/aoe/api.h>

#include <vob/aoe/rendering/CoreShaderSources.h>
#include <vob/aoe/rendering/GraphicTypes.h>
#include <vob/aoe/rendering/MaterialParamsLayout.h>
#include <vob/aoe/rendering/ProgramSources.h>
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

	ProgramSources composeLightClusteringProgramSources(CoreShaderSources const& a_coreShaderSources);

	ProgramSources composeShadingProgramSources(
		CoreShaderSources const& a_coreShaderSources,
		std::string_view a_partialSource,
		std::span<std::string const> a_defines,
		MaterialParamsLayout const& a_paramsLayout,
		ShadingPass a_shadingPass,
		ModelType a_modelType,
		bool a_isAlphaMasked);

	ProgramSources composeDepthProgramSources(CoreShaderSources const& a_coreShaderSources, ModelType a_modelType);

	ProgramSources composeAlphaMaskedDepthProgramSources(
		CoreShaderSources const& a_coreShaderSources,
		std::string_view a_partialSource,
		std::span<std::string const> a_defines,
		MaterialParamsLayout const& a_paramsLayout,
		ModelType a_modelType);

	ProgramSources composeShadowMapProgramSources(CoreShaderSources const& a_coreShaderSources, ModelType a_modelType);

	ProgramSources composeAlphaMaskedShadowMapProgramSources(
		CoreShaderSources const& a_coreShaderSources,
		std::string_view a_partialSource,
		std::span<std::string const> a_defines,
		MaterialParamsLayout const& a_paramsLayout,
		ModelType a_modelType);

	ProgramSources composeQuadProgramSources(
		CoreShaderSources const& a_coreShaderSources, std::string_view a_fragmentShaderSource);

	ProgramSources composeSsaoDepthProgramSources(CoreShaderSources const& a_coreShaderSources);

	ProgramSources composeSsaoProgramSources(CoreShaderSources const& a_coreShaderSources);

	ProgramSources composeSsaoBlurProgramSources(CoreShaderSources const& a_coreShaderSources);

	ProgramSources composeSsrProgramSources(
		CoreShaderSources const& a_coreShaderSources, std::string_view a_skyPartialSource);

	ProgramSources composeHiZReduceProgramSources(CoreShaderSources const& a_coreShaderSources);

	ProgramSources composeSsrPrefilterProgramSources(CoreShaderSources const& a_coreShaderSources);

	ProgramSources composeSsrDownsampleProgramSources(CoreShaderSources const& a_coreShaderSources);

	ProgramSources composeSkyProgramSources(
		CoreShaderSources const& a_coreShaderSources, std::string_view a_skyPartialSource);

	ProgramSources composeSkyIrradianceProgramSources(
		CoreShaderSources const& a_coreShaderSources, std::string_view a_skyPartialSource);

	ProgramSources composeOpaqueCompositionProgramSources(CoreShaderSources const& a_coreShaderSources);

	ProgramSources composeDebugProgramSources(CoreShaderSources const& a_coreShaderSources);

	ProgramSources composeDebugGeometryProgramSources(CoreShaderSources const& a_coreShaderSources);

	GraphicId createProgram(ProgramSources const& a_programSources, GraphicId a_optionalProgramId = k_invalidId);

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
