#pragma once

#include <vob/aoe/loading/WorldLoadBudgetContext.h>

#include <vob/aoe/engine/EcsWorldDataAccess.h>
#include <vob/aoe/spacetime/KestenTickBudgetContext.h>


namespace vob::aoelo
{
	class KestenWorldLoadBudgetSystem
	{
	public:
		void init(aoeng::EcsWorldDataAccessRegistrar& a_wdar);
		void execute(aoeng::EcsWorldDataAccessProvider const& a_wdap) const;

	private:
		aoeng::EcsWorldContextRef<aoest::KestenTickBudgetContext const> m_kestenTickBudgetCtx;
		aoeng::EcsWorldContextRef<WorldLoadBudgetContext> m_worldLoadBudgetCtx;
	};
}
