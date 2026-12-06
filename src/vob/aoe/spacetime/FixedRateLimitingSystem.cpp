#include <vob/aoe/spacetime/FixedRateLimitingSystem.h>

#include <vob/aoe/spacetime/TimeUtils.h>

#include <tracy/Tracy.hpp>


namespace vob::aoest
{
	void FixedRateLimitingSystem::init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
	{
		m_fixedRateTimeContext.init(a_wdar);
	}

	void FixedRateLimitingSystem::execute(aoeng::EcsWorldDataAccessProvider const& a_wdap) const
	{
		auto& fixedRateTimeContext = m_fixedRateTimeContext.get(a_wdap);
		sleepUntil(fixedRateTimeContext.tickStartTime + fixedRateTimeContext.tickDuration);
	}
}
