#pragma once

#include "vob/aoe/rendering/data/ShaderSource.h"

#include <vob/aoe/data/FilesystemIndexer.h>
#include <vob/aoe/data/Table.h>

#include <filesystem>
#include <set>
#include <string>
#include <typeindex>
#include <utility>


namespace vob::aoegl
{
	class ShaderSourceLoader
	{
	public:
		ShaderSourceLoader(
			aoedt::FilesystemIndexer const& a_indexer, aoedt::Table<std::pmr::string> const& a_stringTable);

		ShaderSource load(std::filesystem::path const& a_path) const;

		void collectDependencies(
			std::filesystem::path const& a_path,
			std::set<std::pair<std::type_index, std::filesystem::path>>& o_dependencies) const;

	private:
		aoedt::FilesystemIndexer const& m_indexer;
		aoedt::Table<std::pmr::string> const& m_stringTable;
	};
}
