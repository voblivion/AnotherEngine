#include <vob/aoe/spacetime/DebugSimulationFrameTimeExporter.h>

#include <vob/aoe/spacetime/DebugSimulationFrameTimeHistoryContext.h>


namespace vob::aoest
{
	void DebugSimulationFrameTimeExporter::init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
	{
		m_debugFrameTimeCtx.init(a_wdar);
	}

	void DebugSimulationFrameTimeExporter::execute(
		aoeng::EcsWorldDataAccessProvider const& a_wdap,
		[[maybe_unused]] entt::registry& a_excRegistry,
		aoexc::EventPool& a_excEvents) const
	{
		auto const frameTime = m_debugFrameTimeCtx.get(a_wdap).frameTime;
		a_excEvents.addEvent(DebugSimulationFrameTimeEvent{ static_cast<float>(frameTime.count()) / 1'000'000 });
	}
}
