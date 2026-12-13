#pragma once

#include <vob/aoe/loading/WorldLoadBudgetContext.h>
#include <vob/aoe/loading/WorldLoadContext.h>

#include <vob/aoe/engine/EcsWorldDataAccess.h>


namespace vob::aoelo
{
	class WorldLoadSystem
	{
	public:
		void init(aoeng::EcsWorldDataAccessRegistrar& a_wdar);
		void execute(aoeng::EcsWorldDataAccessProvider const& a_wdap) const;

	private:
		aoeng::EcsWorldContextRef<WorldLoadContext> m_worldLoadCtx;
		aoeng::EcsWorldContextRef<WorldLoadBudgetContext const> m_worldLoadBudgetCtx;
		aoeng::EcsWorldGameControllerRef m_gameController;
	};
}
