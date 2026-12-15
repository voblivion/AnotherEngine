#include <vob/aoe/ecs/OwnedEntityCleanupSystem.h>


namespace vob::aoecs
{
	void OwnedEntityCleanupSystem::init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
	{
		m_registry.init(a_wdar);
	}

	void OwnedEntityCleanupSystem::execute(aoeng::EcsWorldDataAccessProvider const& a_wdap) const
	{
		auto& registry = m_registry.get(a_wdap);
		for (auto [entity, ownerCmp] : registry.view<OwnerComponent const>().each())
		{
			if (!registry.valid(ownerCmp.owner))
			{
				registry.destroy(entity);
			}
		}
	}
}
