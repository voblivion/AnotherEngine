#pragma once

#include <vob/aoe/engine/EcsWorldDataAccess.h>
#include <vob/aoe/exchange/EventPool.h>
#include <vob/aoe/spacetime/DebugSimulationFrameTimeHistoryContext.h>

#include <entt/entt.hpp>


namespace vob::aoest
{
	class DebugSimulationFrameTimeImporter
	{
	public:
		void init(aoeng::EcsWorldDataAccessRegistrar& a_wdar);

		void execute(
			aoeng::EcsWorldDataAccessProvider const& a_wdap,
			entt::registry const& a_excRegistry,
			aoexc::EventPool const& a_excEvents) const;

	private:
		aoeng::EcsWorldContextRef<DebugSimulationFrameTimeHistoryContext> m_debugSimulationFrameTimeHistoryCtx;
	};
}
