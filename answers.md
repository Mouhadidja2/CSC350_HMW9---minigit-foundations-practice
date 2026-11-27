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
