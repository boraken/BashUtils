# Bash Utils

C reimplementations of the Unix `cat` and `grep` utilities.

## Build

```sh
cd src/cat  && make
cd src/grep && make
make test             # diff-based integration tests vs. the system utilities
```

## cat

```sh
s21_cat [OPTION]... [FILE]...
```

| Flag | GNU long form | Description |
| ---- | ------------- | ----------- |
| `-b` | `--number-nonblank` | Number non-empty lines only |
| `-e` | `-E` (no `-v`) | Display end-of-line as `$` (implies `-v`) |
| `-n` | `--number` | Number all output lines |
| `-s` | `--squeeze-blank` | Collapse repeated blank lines |
| `-t` | `-T` (no `-v`) | Display tabs as `^I` (implies `-v`) |

## grep

```sh
s21_grep [OPTION]... PATTERNS [FILE]...
```

| Flag | Description |
| ---- | ----------- |
| `-e` | Use the next argument as a pattern |
| `-i` | Case-insensitive match |
| `-v` | Invert match |
| `-c` | Print only the count of matching lines |
| `-l` | Print only the names of matching files |
| `-n` | Prefix each match with its line number |
| `-h` | Suppress filename prefixes |
| `-s` | Suppress errors for missing/unreadable files |
| `-f` | Read patterns from a file |
| `-o` | Print only the matched parts |

Flags combine (e.g. `-iv`, `-in`). Regex matching uses the POSIX `regex` library.

## Notes

- Sources, headers and Makefiles live in `src/cat/` and `src/grep/`.
- Integration tests compare output against the real utilities across every flag and input.
