#include <vob/aoe/exchange/EntityImporter.h>


namespace vob::aoexc
{
	void EntityImporter::init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
	{
		m_registry.init(a_wdar);
		m_entitySyncCtx.init(a_wdar);
	}

	void EntityImporter::execute(
		aoeng::EcsWorldDataAccessProvider const& a_wdap,
		entt::registry const& a_excRegistry,
		[[maybe_unused]] EventPool const& a_excEvents) const
	{
		using entity_traits = entt::entt_traits<entt::entity>;

		auto& registry = m_registry.get(a_wdap);
		auto& entitySyncCtx = m_entitySyncCtx.get(a_wdap);

		auto const& theirToOurMappings = entitySyncCtx.getTheirToOurMappings();
		for (size_t index = 0; index < theirToOurMappings.size(); ++index)
		{
			auto const ourEntity = theirToOurMappings[index].mappedEntity;
			if (ourEntity == entt::null)
			{
				continue;
			}

			auto const theirEntity = entity_traits::construct(
				static_cast<entity_traits::entity_type>(index), theirToOurMappings[index].version);
			if (a_excRegistry.valid(theirEntity))
			{
				continue;
			}

			entitySyncCtx.unMapEntities(ourEntity);
			if (registry.valid(ourEntity))
			{
				registry.destroy(ourEntity);
			}
		}

		for (auto const [theirEntity] : a_excRegistry.storage<entt::entity>()->each())
		{
			if (entitySyncCtx.tryGetOurEntity(theirEntity) != entt::null)
			{
				continue;
			}

			entitySyncCtx.mapEntities(registry.create(), theirEntity);
		}
	}
}
