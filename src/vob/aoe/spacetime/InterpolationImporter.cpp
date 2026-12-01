#include <vob/aoe/spacetime/InterpolationImporter.h>

#include <vob/aoe/spacetime/InterpolationExchangeContext.h>
#include <vob/aoe/spacetime/PositionComponent.h>
#include <vob/aoe/spacetime/RotationComponent.h>


namespace vob::aoest
{
	void InterpolationImporter::init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
	{
		m_interpolatedEntities.init(a_wdar);
		m_toOurEntity.init(a_wdar);
	}

	void InterpolationImporter::execute(
		aoeng::EcsWorldDataAccessProvider const& a_wdap,
		entt::registry const& a_excRegistry,
		[[maybe_unused]] aoexc::EventPool const& a_excEvents) const
	{
		auto const interpolatedEntities = m_interpolatedEntities.get(a_wdap);
		auto const targetTime = a_excRegistry.ctx().get<InterpolationExchangeContext>().targetTime;
		for (auto [excEntity, excPositionCmp, excRotationCmp]
			: a_excRegistry.view<PositionComponent, RotationComponent>().each())
		{
			auto const entity = m_toOurEntity(a_wdap, excEntity);
			if (!interpolatedEntities.contains(entity))
			{
				continue;
			}

			auto [interpolatedPositionCmp, interpolatedRotationCmp, interpolationTimeCmp] =
				interpolatedEntities.get(entity);
			interpolatedPositionCmp.positions[interpolatedPositionCmp.endIndex] = excPositionCmp.value;
			interpolatedRotationCmp.rotations[interpolatedRotationCmp.endIndex] = excRotationCmp.value;
			interpolationTimeCmp.times[interpolationTimeCmp.endIndex] = targetTime;
			interpolationTimeCmp.endIndex = (interpolationTimeCmp.endIndex + 1) % interpolationTimeCmp.times.size();
			interpolatedPositionCmp.endIndex = interpolationTimeCmp.endIndex;
			interpolatedRotationCmp.endIndex = interpolationTimeCmp.endIndex;
		}
	}
}
