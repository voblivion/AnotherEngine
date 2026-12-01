#include <vob/aoe/spacetime/DebugSimulationFrameTimeImporter.h>

#include <vob/misc/std/container_util.h>


namespace vob::aoest
{
	void DebugSimulationFrameTimeImporter::init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
	{
		m_debugSimulationFrameTimeHistoryCtx.init(a_wdar);
	}

	void DebugSimulationFrameTimeImporter::execute(
		aoeng::EcsWorldDataAccessProvider const& a_wdap,
		[[maybe_unused]] entt::registry const& a_excRegistry,
		aoexc::EventPool const& a_excEvents) const
	{
		auto& historyCtx = m_debugSimulationFrameTimeHistoryCtx.get(a_wdap);
		if (mistd::isize(historyCtx.durationsInMs) != historyCtx.historyLength)
		{
			historyCtx.durationsInMs.resize(historyCtx.historyLength, 0.0f);
			if (historyCtx.nextIndex >= historyCtx.historyLength)
			{
				historyCtx.nextIndex = 0;
			}
		}

		for (auto const event : a_excEvents.getEvents<DebugSimulationFrameTimeEvent>())
		{
			historyCtx.durationsInMs[historyCtx.nextIndex] = event.durationInMs;
			historyCtx.nextIndex = (historyCtx.nextIndex + 1) % historyCtx.historyLength;
		}
	}
}
