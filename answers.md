# Exercise 1: Predict the output

Assuming Linux, my predictions before running the probe:

| Line | Prediction |
| a | `repo/.minigit/HEAD` |
| b | `/HEAD` |
| c | `notes.txt` |
| d | `docs` |
| e | `1` |
| f | an empty string |

Because the statements do not print separators or newlines, I predict the
combined output will be:

```text
repo/.minigit/HEAD/HEADnotes.txtdocs1
```

## Probe results

I compiled and ran a small C++ program with each expression on its own
output line. It printed:

```text
repo/.minigit/HEAD
/HEAD
notes.txt
docs
1
.txt
```

My prediction for line f was wrong: extension() returns .txt, including
the leading dot. The actual combined output, with no separators or newlines,
is:

```text
repo/.minigit/HEAD/HEADnotes.txtdocs1.txt
```

# Exercise 2: Find the bug: lost newlines

`std::getline` reads characters up to the newline delimiter and removes that
delimiter from `line`. Since the loop appends only `line`, the newline
characters are lost, so `"a\nb\n"` becomes `"ab"`.

To preserve the file contents exactly, read the stream's characters directly
instead of reading and reassembling lines:

```cpp
#include <fstream>
#include <filesystem>
#include <iterator>
#include <string>

std::string readAll(const std::filesystem::path& file) {
    std::ifstream input(file, std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(input),
                       std::istreambuf_iterator<char>());
}
```

Binary mode avoids translating line endings, and reading the characters
directly preserves whether or not the file ends with a newline.

# Exercise 3: Find the bugs: two path mistakes

1. root.string() + "/.minigit" manually builds a path from a string and
   hard-codes a separator. Compose paths with operator/ instead so the
   filesystem handles the platform's path syntax.
2. "/HEAD" begins with a root-directory separator. Appending it resets the
   path instead of adding a HEAD child to .minigit (for example, on Linux
   the result is `/HEAD`). Use the relative component `"HEAD"`.

```cpp
std::filesystem::path metadataDirectory(
    const std::filesystem::path& root) {
    return root / ".minigit";
}

std::filesystem::path headFile(const std::filesystem::path& root) {
    return metadataDirectory(root) / "HEAD";
}
```

# Exercise 4: Fill in the blanks

```cpp
bool save(const std::filesystem::path& file, const std::string& text) {
    if (!file.parent_path().empty()) {
        std::filesystem::create_directories(file.parent_path());
    }
    std::ofstream output(file);
    if (!output) {
        return false;
    }
    output << text;
    output.flush();
    return output.good();
}
```

The parent path check avoids trying to create directories for a file directly
in the current directory. create_directories creates any missing parent
folders, and checking the stream after flushing reports write errors as well
as open errors.
