#pragma once

#include <vob/aoe/engine/EcsEntitySyncContext.h>
#include <vob/aoe/engine/EcsWorldDataAccess.h>
#include <vob/aoe/exchange/EventPool.h>

#include <entt/entt.hpp>


namespace vob::aoexc
{
	class EntityImporter
	{
	public:
		void init(aoeng::EcsWorldDataAccessRegistrar& a_wdar);

		void execute(
			aoeng::EcsWorldDataAccessProvider const& a_wdap,
			entt::registry const& a_excRegistry,
			EventPool const& a_excEvents) const;

	private:
		aoeng::EcsWorldRegistryRef m_registry;
		aoeng::EcsWorldContextRef<aoeng::EcsEntitySyncContext> m_entitySyncCtx;
	};
}
