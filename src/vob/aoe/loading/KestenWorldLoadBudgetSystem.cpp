#include <vob/aoe/loading/KestenWorldLoadBudgetSystem.h>


namespace vob::aoelo
{
	void KestenWorldLoadBudgetSystem::init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
	{
		m_kestenTickBudgetCtx.init(a_wdar);
		m_worldLoadBudgetCtx.init(a_wdar);
	}

	void KestenWorldLoadBudgetSystem::execute(aoeng::EcsWorldDataAccessProvider const& a_wdap) const
	{
		m_worldLoadBudgetCtx.get(a_wdap).budget = m_kestenTickBudgetCtx.get(a_wdap).budget;
	}
}
