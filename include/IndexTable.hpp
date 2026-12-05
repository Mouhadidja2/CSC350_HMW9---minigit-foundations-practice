#pragma once

#include <filesystem>

class IndexTable
{
public:
    explicit IndexTable(const std::filesystem::path& indexFile);

    const std::filesystem::path& indexFilePath() const;

private:
    std::filesystem::path indexFile_;
};
