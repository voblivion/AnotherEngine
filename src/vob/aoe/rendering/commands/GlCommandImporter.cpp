#include "vob/aoe/rendering/commands/GlCommandImporter.h"

#include <cstdint>
#include <utility>


namespace vob::aoegl
{
	void GlCommandImporter::init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
	{
		m_glCommandPostingCtx.init(a_wdar);
	}

	void GlCommandImporter::execute(
		aoeng::EcsWorldDataAccessProvider const& a_wdap,
		[[maybe_unused]] entt::registry const& a_excRegistry,
		aoexc::EventPool& a_excEvents) const
	{
		auto& glCommandPostingCtx = m_glCommandPostingCtx.get(a_wdap);
		auto const commands = a_excEvents.consumeEvents<GlCommand>();
		for (auto& command : commands)
		{
			glCommandPostingCtx.commands.push_back(std::move(command));
		}
		glCommandPostingCtx.nextCommandId = GlCommandId{
			static_cast<int64_t>(glCommandPostingCtx.nextCommandId) + static_cast<int64_t>(commands.size()) };
	}
}
