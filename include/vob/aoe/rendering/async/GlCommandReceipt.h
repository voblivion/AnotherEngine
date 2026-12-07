#pragma once

#include "vob/aoe/rendering/GraphicTypes.h"
#include "vob/aoe/rendering/commands/GlCommand.h"

#include <vob/misc/coroutine/async_value.h>

#include <memory>
#include <utility>


namespace vob::aoegl
{
	class GlCommandReceipt
	{
	public:
		GlCommandReceipt(GlCommandId a_id, std::shared_ptr<misco::async_value<GraphicId>> a_result)
			: m_id{ a_id }
			, m_result{ std::move(a_result) }
		{
		}

		GlCommandId getId() const noexcept
		{
			return m_id;
		}

		operator GlCommandInput() const
		{
			if (m_result->has_value())
			{
				return GlCommandInput{ m_result->value() };
			}

			return GlCommandInput{ m_id };
		}

		auto operator co_await() const noexcept
		{
			return m_result->operator co_await();
		}

	private:
		GlCommandId m_id;
		std::shared_ptr<misco::async_value<GraphicId>> m_result;
	};
}
