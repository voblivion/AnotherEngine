#pragma once

#include <vob/aoe/engine/EcsWorldDataAccess.h>
#include <vob/aoe/exchange/EventPool.h>
#include <vob/aoe/input/GameInputContext.h>
#include <vob/aoe/input/PresentationInputBindingContext.h>

#include <entt/entt.hpp>


namespace vob::aoein
{
	class PresentationInputImporter
	{
	public:
		void init(aoeng::EcsWorldDataAccessRegistrar& a_wdar);

		void clearTransients(aoeng::EcsWorldDataAccessProvider const& a_wdap) const;

		void execute(
			aoeng::EcsWorldDataAccessProvider const& a_wdap,
			entt::registry const& a_excRegistry,
			aoexc::EventPool const& a_excEvents) const;

	private:
		aoeng::EcsWorldContextRef<PresentationInputBindingContext const> m_presentationInputBindingCtx;
		aoeng::EcsWorldContextRef<GameInputContext> m_gameInputCtx;
	};
}
