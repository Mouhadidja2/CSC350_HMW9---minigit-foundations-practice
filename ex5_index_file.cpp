// Exercise 5: add a new path function by following an existing one.
#include <filesystem>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

int failures = 0;
void check(bool condition, const std::string& message) {
    std::cout << (condition ? "  PASS  " : "  FAIL  ") << message << '\n';
    if (!condition) ++failures;
}

fs::path metadataDirectory(const fs::path& root) {
    return root / ".minigit";
}

// Return the index file path beneath the repository metadata directory.
fs::path indexFile(const fs::path& root) {
    return metadataDirectory(root) / "index.txt";
}

int main() {
    const fs::path root = "course/repo";
    check(indexFile(root) == root / ".minigit" / "index.txt", "index file for course/repo");
    check(indexFile(root).filename() == "index.txt", "file name is index.txt");
    check(indexFile(root).parent_path() == metadataDirectory(root), "index file is inside .minigit");

    const fs::path teamRoot = "course/team/repo";
    check(indexFile(teamRoot) == teamRoot / ".minigit" / "index.txt",
          "index file for course/team/repo");

    return failures == 0 ? 0 : 1;
}
