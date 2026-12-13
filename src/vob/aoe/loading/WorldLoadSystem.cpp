#include <vob/aoe/loading/WorldLoadSystem.h>

#include <vob/aoe/engine/game.h>
#include <vob/aoe/spacetime/TimeUtils.h>

#include <chrono>


namespace vob::aoelo
{
	void WorldLoadSystem::init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
	{
		m_worldLoadCtx.init(a_wdar);
		m_worldLoadBudgetCtx.init(a_wdar);
		m_gameController.init(a_wdar);
	}

	void WorldLoadSystem::execute(aoeng::EcsWorldDataAccessProvider const& a_wdap) const
	{
		auto& worldLoadCtx = m_worldLoadCtx.get(a_wdap);
		auto const deadline = std::chrono::high_resolution_clock::now() + m_worldLoadBudgetCtx.get(a_wdap).budget;

		while (!worldLoadCtx.queue->empty() && std::chrono::high_resolution_clock::now() < deadline)
		{
			worldLoadCtx.queue->resume_one();
		}

		if (worldLoadCtx.rootTask.is_done())
		{
			m_gameController.get(a_wdap).requestSwitchWorld(
				[world = worldLoadCtx.rootTask.result()](aoeng::Application&) { return world; });
		}
		else
		{
			aoest::sleepUntil(deadline);
		}
	}
}
