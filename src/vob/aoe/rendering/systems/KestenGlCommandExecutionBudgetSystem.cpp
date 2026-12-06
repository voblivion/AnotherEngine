#include "vob/aoe/rendering/systems/KestenGlCommandExecutionBudgetSystem.h"


namespace vob::aoegl
{
	void KestenGlCommandExecutionBudgetSystem::init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
	{
		m_kestenTickBudgetCtx.init(a_wdar);
		m_glCommandExecutionBudgetCtx.init(a_wdar);
	}

	void KestenGlCommandExecutionBudgetSystem::execute(aoeng::EcsWorldDataAccessProvider const& a_wdap) const
	{
		m_glCommandExecutionBudgetCtx.get(a_wdap).budget = m_kestenTickBudgetCtx.get(a_wdap).budget;
	}
}
