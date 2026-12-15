#pragma once

#include <vob/aoe/ecs/OwnerComponent.h>
#include <vob/aoe/engine/EcsWorldDataAccess.h>


namespace vob::aoecs
{
	class OwnedEntityCleanupSystem
	{
	public:
		void init(aoeng::EcsWorldDataAccessRegistrar& a_wdar);

		void execute(aoeng::EcsWorldDataAccessProvider const& a_wdap) const;

	private:
		aoeng::EcsWorldRegistryRef m_registry;
	};
}
