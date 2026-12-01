#include <vob/aoe/spacetime/InterpolationExporter.h>

#include <vob/aoe/spacetime/InterpolationExchangeContext.h>

#include <chrono>


namespace vob::aoest
{
	void InterpolationExporter::init([[maybe_unused]] aoeng::EcsWorldDataAccessRegistrar& a_wdar)
	{
	}

	void InterpolationExporter::execute(
		[[maybe_unused]] aoeng::EcsWorldDataAccessProvider const& a_wdap,
		entt::registry& a_excRegistry,
		[[maybe_unused]] aoexc::EventPool& a_excEvents) const
	{
		a_excRegistry.ctx().emplace<InterpolationExchangeContext>().targetTime =
			std::chrono::high_resolution_clock::now();
	}
}
