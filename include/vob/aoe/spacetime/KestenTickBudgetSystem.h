#pragma once

#include <vob/aoe/spacetime/KestenTickBudgetContext.h>
#include <vob/aoe/spacetime/TimeContext.h>

#include <vob/aoe/engine/EcsWorldDataAccess.h>


namespace vob::aoest
{
	class KestenTickBudgetSystem
	{
	public:
		void init(aoeng::EcsWorldDataAccessRegistrar& a_wdar);

		void execute(aoeng::EcsWorldDataAccessProvider const& a_wdap) const;

	private:
		aoeng::EcsWorldContextRef<TimeContext const> m_timeCtx;
		aoeng::EcsWorldContextRef<KestenTickBudgetContext> m_kestenTickBudgetCtx;
	};
}
