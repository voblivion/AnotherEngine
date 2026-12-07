#include "vob/aoe/rendering/commands/GlCommandExporter.h"

#include <utility>


namespace vob::aoegl
{
	void GlCommandExporter::init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
	{
		m_glCommandPostingCtx.init(a_wdar);
	}

	void GlCommandExporter::execute(
		aoeng::EcsWorldDataAccessProvider const& a_wdap,
		[[maybe_unused]] entt::registry& a_excRegistry,
		aoexc::EventPool& a_excEvents) const
	{
		auto& glCommandPostingCtx = m_glCommandPostingCtx.get(a_wdap);
		for (auto& command : glCommandPostingCtx.commands)
		{
			a_excEvents.addEvent(std::move(command));
		}
		glCommandPostingCtx.commands.clear();
	}
}
