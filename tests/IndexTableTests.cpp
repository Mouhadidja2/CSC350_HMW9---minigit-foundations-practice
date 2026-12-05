#include "IndexTable.hpp"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

namespace fs = std::filesystem;

bool check(bool condition, const char* message)
{
    if (!condition)
    {
        std::cerr << "FAILED: " << message << '\n';
        return false;
    }
    return true;
}

int main()
{
    const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
    const fs::path tempRoot = fs::temp_directory_path() /
                              ("index-table-tests-" + std::to_string(stamp));
    const fs::path relativePath = fs::path("relative") /
                                  ("index-table-tests-" + std::to_string(stamp)) /
                                  "nested" / "index.txt";
    const fs::path missingPath = tempRoot / "missing" / "nested" / "index.txt";
    const fs::path existingPath = tempRoot / "existing" / "nested" / "index.txt";
    bool passed = true;

    {
        const IndexTable relativeTable(relativePath);
        passed &= check(relativeTable.indexFilePath().native() == relativePath.native(),
                        "preserves a relative path without normalization");
        passed &= check(!fs::exists(relativePath),
                        "does not create a relative path during construction");

        const IndexTable missingTable(missingPath);
        passed &= check(missingTable.indexFilePath() == missingPath,
                        "stores a nonexistent nested absolute path");
        passed &= check(!fs::exists(tempRoot),
                        "does not create directories for a nonexistent path");
    }

    fs::create_directories(existingPath.parent_path());
    {
        std::ofstream output(existingPath, std::ios::binary);
        output << "existing index contents";
        passed &= check(static_cast<bool>(output), "creates the existing-path test fixture");
    }

    {
        const IndexTable existingTable(existingPath);
        passed &= check(existingTable.indexFilePath().native() == existingPath.native(),
                        "stores an existing absolute path");

        std::ifstream input(existingPath, std::ios::binary);
        const std::string contents((std::istreambuf_iterator<char>(input)),
                                   std::istreambuf_iterator<char>());
        passed &= check(contents == "existing index contents",
                        "leaves an existing index file unchanged");
    }

    fs::remove_all(tempRoot);
    return passed ? 0 : 1;
}
