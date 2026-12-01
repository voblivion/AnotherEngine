#pragma once

#include <vob/aoe/engine/EcsWorldDataAccess.h>
#include <vob/aoe/exchange/EventPool.h>
#include <vob/aoe/spacetime/DebugFrameTimeContext.h>

#include <entt/entt.hpp>


namespace vob::aoest
{
	class DebugSimulationFrameTimeExporter
	{
	public:
		void init(aoeng::EcsWorldDataAccessRegistrar& a_wdar);

		void execute(
			aoeng::EcsWorldDataAccessProvider const& a_wdap,
			entt::registry& a_excRegistry,
			aoexc::EventPool& a_excEvents) const;

	private:
		aoeng::EcsWorldContextRef<DebugFrameTimeContext const> m_debugFrameTimeCtx;
	};
}
