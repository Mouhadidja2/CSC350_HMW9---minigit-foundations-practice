#include "IndexTable.hpp"

IndexTable::IndexTable(const std::filesystem::path& indexFile)
    : indexFile_(indexFile)
{
}

const std::filesystem::path& IndexTable::indexFilePath() const
{
    return indexFile_;
}
