#include "vob/aoe/rendering/systems/ApplyRenderSceneConfigSystem.h"

#include "vob/aoe/rendering/RenderSceneResourcesUtils.h"


namespace vob::aoegl
{
	void ApplyRenderSceneConfigSystem::init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
	{
		m_windowCtx.init(a_wdar);
		m_gpuDeleteQueueCtx.init(a_wdar);
		m_renderSceneCtx.init(a_wdar);
	}

	void ApplyRenderSceneConfigSystem::execute(aoeng::EcsWorldDataAccessProvider const& a_wdap) const
	{
		auto const windowSize = m_windowCtx.get(a_wdap).window.get().getSize();
		if (windowSize.x <= 0 || windowSize.y <= 0)
		{
			return;
		}

		auto& renderSceneCtx = m_renderSceneCtx.get(a_wdap);
		auto const& config = renderSceneCtx.config.get();
		auto& deleteQueue = m_gpuDeleteQueueCtx.get(a_wdap).deleteQueue.get();
		if (!renderSceneCtx.applied.has_value())
		{
			renderSceneCtx.resources = createGpuRenderSceneResources(config, windowSize, deleteQueue);
		}
		else
		{
			updateGpuRenderSceneResources(
				renderSceneCtx.applied->config,
				renderSceneCtx.applied->windowSize,
				config,
				windowSize,
				deleteQueue,
				renderSceneCtx.resources);
		}

		renderSceneCtx.applied = RenderSceneContext::Applied{ config, windowSize };
	}
}
