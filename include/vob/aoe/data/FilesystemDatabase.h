#pragma once

#include <vob/aoe/data/Cache.h>
#include <vob/aoe/data/Database.h>
#include <vob/aoe/data/FilesystemIndexer.h>
#include <vob/aoe/debug/Check.h>

#include <algorithm>
#include <future>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <utility>
#include <vector>


namespace vob::aoedt
{
#ifndef NDEBUG
	namespace detail
	{
		inline thread_local std::vector<std::pair<void const*, Id>> t_loadStack;
	}
#endif

	template <typename TLoader>
	struct FileLoaderTraits
	{
		using Type = decltype(
			std::declval<TLoader const>().load(std::declval<std::filesystem::path const&>()));
	};

	template <typename TLoader>
	class FilesystemDatabase final
		: public Database<typename FileLoaderTraits<TLoader>::Type>
	{
		using DataType = typename FileLoaderTraits<TLoader>::Type;
	public:
		explicit FilesystemDatabase(FilesystemIndexer const& a_indexer, TLoader&& a_loader)
			: m_indexer{ a_indexer }
			, m_loader{ std::move(a_loader) }
		{}

		template <typename... TArgs>
		explicit FilesystemDatabase(FilesystemIndexer const& a_indexer, TArgs&&... a_args)
			: m_indexer{ a_indexer }
			, m_loader{ std::forward<TArgs>(a_args)... }
		{
		}

		std::shared_ptr<DataType const> find(Id const a_id) const final override
		{
#ifndef NDEBUG
			auto& loadStack = detail::t_loadStack;
			auto const loadKey = std::pair<void const*, Id>{ this, a_id };
			if (!VOB_AOE_CHECK_BREAK(
					std::ranges::find(loadStack, loadKey) == loadStack.end(),
					"Cyclic hard reference: {}.",
					m_indexer.findPath(a_id)->generic_string()))
			{
				return nullptr;
			}
#endif

			auto lock = std::unique_lock{ m_mutex };
			auto const cached = m_cache.findOrErase(a_id);
			if (cached != nullptr)
			{
				return cached;
			}

			auto const pendingLoadIt = m_pendingLoads.find(a_id);
			if (pendingLoadIt != m_pendingLoads.end())
			{
				auto const pendingLoad = pendingLoadIt->second;
				lock.unlock();
				return pendingLoad.get();
			}

			auto promise = std::promise<std::shared_ptr<DataType>>{};
			m_pendingLoads.emplace(a_id, promise.get_future().share());
			lock.unlock();

#ifndef NDEBUG
			loadStack.push_back(loadKey);
#endif
			auto const data = load(a_id);
#ifndef NDEBUG
			loadStack.pop_back();
#endif

			lock.lock();
			m_cache.update(a_id, data);
			m_pendingLoads.erase(a_id);
			lock.unlock();

			promise.set_value(data);
			return data;
		}

		auto const& getIndexer()
		{
			return m_indexer;
		}

		auto const& getLoader()
		{
			return m_loader;
		}

	private:
		FilesystemIndexer const& m_indexer;
		TLoader m_loader;
		mutable std::mutex m_mutex;
		mutable Cache<DataType> m_cache;
		mutable std::unordered_map<Id, std::shared_future<std::shared_ptr<DataType>>> m_pendingLoads;

		std::shared_ptr<DataType> load(Id const a_id) const
		{
			auto const filePath = m_indexer.findPath(a_id);
			if (filePath == nullptr)
			{
				return nullptr;
			}

			// TODO allocate_shared
			return std::make_shared<DataType>(m_loader.load(*filePath));
		}
	};
}
