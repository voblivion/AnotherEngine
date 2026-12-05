#pragma once

#include "vob/aoe/rendering/GraphicTypes.h"
#include "vob/aoe/rendering/RenderSceneConfig.h"
#include "vob/aoe/rendering/resources/GpuRenderScenePrograms.h"
#include "vob/aoe/rendering/resources/GpuRenderSceneResources.h"
#include "vob/aoe/rendering/shaders/defines.h"

#include <vob/misc/std/enum_traits.h>
#include <vob/misc/std/bounded_vector.h>
#include <vob/misc/std/enum_map.h>

#include <entt/entity/entity.hpp>

#include <glm/glm.hpp>

#include <chrono>
#include <functional>
#include <optional>


namespace vob::aoegl
{
	struct RenderSceneContext
	{
		std::reference_wrapper<RenderSceneConfig> config;
		struct Applied
		{
			RenderSceneConfig config;
			glm::ivec2 windowSize;
		};
		std::optional<Applied> applied;

		glm::vec3 sunDir = glm::normalize(glm::vec3{ 0.7f, 0.15f, -1.0f });
		struct SpotLightShadowFade
		{
			entt::entity entity = entt::null;
			float fade = 0.0f;
		};
		mistd::bounded_vector<SpotLightShadowFade, k_spotLightShadowMapsCapacity> spotLightShadowFades;

		GpuRenderScenePrograms programs;
		GpuRenderSceneResources resources;
	};
}
