#pragma once

#include <vob/aoe/engine/EcsWorldDataAccess.h>
#include <vob/aoe/exchange/EventPool.h>
#include <vob/aoe/input/GameInputContext.h>

#include <entt/entt.hpp>


namespace vob::aoein
{
	class PresentationInputExporter
	{
	public:
		void init(aoeng::EcsWorldDataAccessRegistrar& a_wdar);

		void execute(
			aoeng::EcsWorldDataAccessProvider const& a_wdap,
			entt::registry& a_excRegistry,
			aoexc::EventPool& a_excEvents) const;

	private:
		aoeng::EcsWorldContextRef<GameInputContext const> m_gameInputCtx;
	};
}
