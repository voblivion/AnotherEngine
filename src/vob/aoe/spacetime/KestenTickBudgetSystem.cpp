#include <vob/aoe/spacetime/KestenTickBudgetSystem.h>

#include <algorithm>


namespace vob::aoest
{
	void KestenTickBudgetSystem::init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
	{
		m_timeCtx.init(a_wdar);
		m_kestenTickBudgetCtx.init(a_wdar);
	}

	void KestenTickBudgetSystem::execute(aoeng::EcsWorldDataAccessProvider const& a_wdap) const
	{
		auto const elapsedTime = m_timeCtx.get(a_wdap).elapsedTime;
		if (elapsedTime == std::chrono::nanoseconds{ 0 })
		{
			return;
		}

		auto& kestenTickBudgetCtx = m_kestenTickBudgetCtx.get(a_wdap);
		auto const isOverrun =
			elapsedTime > kestenTickBudgetCtx.targetTickDuration * (1.0f + kestenTickBudgetCtx.overrunTolerance);

		if (kestenTickBudgetCtx.isInitialClimb)
		{
			if (!isOverrun)
			{
				kestenTickBudgetCtx.budget = std::min(
					kestenTickBudgetCtx.budget + kestenTickBudgetCtx.initialStep,
					kestenTickBudgetCtx.targetTickDuration);
				return;
			}

			kestenTickBudgetCtx.isInitialClimb = false;
		}

		if (isOverrun != kestenTickBudgetCtx.wasOverrun)
		{
			++kestenTickBudgetCtx.flipCount;
		}
		kestenTickBudgetCtx.wasOverrun = isOverrun;

		auto const step = std::max(
			kestenTickBudgetCtx.minStep,
			std::chrono::duration_cast<std::chrono::nanoseconds>(
				kestenTickBudgetCtx.initialStep / (1.0f + static_cast<float>(kestenTickBudgetCtx.flipCount))));
		auto const error = (isOverrun ? 1.0f : 0.0f) - kestenTickBudgetCtx.targetOverrunRate;
		auto const budget =
			kestenTickBudgetCtx.budget - std::chrono::duration_cast<std::chrono::nanoseconds>(step * error);
		kestenTickBudgetCtx.budget =
			std::clamp(budget, std::chrono::nanoseconds{ 0 }, kestenTickBudgetCtx.targetTickDuration);
	}
}
