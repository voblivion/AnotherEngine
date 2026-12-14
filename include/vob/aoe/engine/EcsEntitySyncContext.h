#pragma once

#include <entt/entt.hpp>

#include <vector>


namespace vob::aoeng
{
	struct EcsEntitySyncContext
	{
	public:
		struct MirroredEntity
		{
			entt::entity ourEntity;
			entt::entity theirEntity;
		};

		struct EntityMapping
		{
			entt::entity mappedEntity = entt::null;
			entt::entt_traits<entt::entity>::version_type version = 0;
		};

		std::vector<EntityMapping> const& getTheirToOurMappings() const
		{
			return m_toOurs;
		}

		entt::entity tryGetOurEntity(entt::entity a_theirEntity) const
		{
			return tryGet(m_toOurs, a_theirEntity);
		}

		entt::entity tryGetTheirEntity(entt::entity a_ourEntity) const
		{
			return tryGet(m_toTheirs, a_ourEntity);
		}

		MirroredEntity createMirroredEntity(entt::registry& a_ourRegistry, entt::registry& a_theirRegistry)
		{
			auto const ourEntity = a_ourRegistry.create();
			auto const theirEntity = a_theirRegistry.create(ourEntity);
			mapEntities(ourEntity, theirEntity);
			return { ourEntity, theirEntity };
		}

		void mapEntities(entt::entity a_ourEntity, entt::entity a_theirEntity)
		{
			set(m_toOurs, a_theirEntity, a_ourEntity);
			set(m_toTheirs, a_ourEntity, a_theirEntity);
		}

		void unMapEntities(entt::entity a_ourEntity)
		{
			auto const theirEntity = tryGet(m_toTheirs, a_ourEntity);
			if (theirEntity == entt::null)
			{
				return;
			}

			reset(m_toTheirs, a_ourEntity);
			if (tryGet(m_toOurs, theirEntity) == a_ourEntity)
			{
				reset(m_toOurs, theirEntity);
			}
		}

	private:
		static entt::entity tryGet(std::vector<EntityMapping> const& a_mappings, entt::entity a_entity)
		{
			auto const index = static_cast<size_t>(entt::to_entity(a_entity));
			if (index < a_mappings.size() && a_mappings[index].version == entt::to_version(a_entity))
			{
				return a_mappings[index].mappedEntity;
			}

			return entt::null;
		}

		static void set(std::vector<EntityMapping>& a_mappings, entt::entity a_entity, entt::entity a_mappedEntity)
		{
			auto const index = static_cast<size_t>(entt::to_entity(a_entity));
			if (index >= a_mappings.size())
			{
				a_mappings.resize(index + 1);
			}
			a_mappings[index].version = entt::to_version(a_entity);
			a_mappings[index].mappedEntity = a_mappedEntity;
		}

		static void reset(std::vector<EntityMapping>& a_mappings, entt::entity a_entity)
		{
			a_mappings[static_cast<size_t>(entt::to_entity(a_entity))].mappedEntity = entt::null;
		}

		std::vector<EntityMapping> m_toOurs;
		std::vector<EntityMapping> m_toTheirs;
	};
}
