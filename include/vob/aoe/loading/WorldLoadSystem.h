#pragma once

#include <vob/aoe/loading/WorldLoadBudgetContext.h>
#include <vob/aoe/loading/WorldLoadContext.h>

#include <vob/aoe/engine/EcsWorldDataAccess.h>
#include <vob/aoe/engine/game.h>
#include <vob/aoe/spacetime/TimeUtils.h>

#include <chrono>
#include <memory>


namespace vob::aoelo
{
	template <typename TWorldLoader>
	class WorldLoadSystem
	{
	public:
		void init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
		{
			m_worldLoadCtx.init(a_wdar);
			m_worldLoadBudgetCtx.init(a_wdar);
			m_gameController.init(a_wdar);
			m_worldLoader.init(a_wdar);
		}

		void execute(aoeng::EcsWorldDataAccessProvider const& a_wdap) const
		{
			auto& worldLoadCtx = m_worldLoadCtx.get(a_wdap);
			auto const deadline =
				std::chrono::high_resolution_clock::now() + m_worldLoadBudgetCtx.get(a_wdap).budget;

			if (!worldLoadCtx.rootTask.has_value())
			{
				worldLoadCtx.rootTask.emplace(m_worldLoader(a_wdap));
				worldLoadCtx.rootTask->start(*worldLoadCtx.queue);
			}

			while (!worldLoadCtx.queue->empty() && std::chrono::high_resolution_clock::now() < deadline)
			{
				worldLoadCtx.queue->resume_one();
			}

			if (worldLoadCtx.rootTask->is_done())
			{
				m_gameController.get(a_wdap).requestSwitchWorld(
					[world = worldLoadCtx.rootTask->result()](aoeng::Application&) { return world; });
			}
			else
			{
				aoest::sleepUntil(deadline);
			}
		}

	private:
		aoeng::EcsWorldContextRef<WorldLoadContext> m_worldLoadCtx;
		aoeng::EcsWorldContextRef<WorldLoadBudgetContext const> m_worldLoadBudgetCtx;
		aoeng::EcsWorldGameControllerRef m_gameController;
		TWorldLoader m_worldLoader;
	};
}
