# Trie CLI

Interactive C++20 CLI implementing named string sets backed by a Trie.

## Build & Run

```bash
cmake -S . -B build
cmake --build build
./build/trie
```

Requires CMake 3.16+ and a C++20 compiler.

## Commands

All commands end with `;` and keywords are case-insensitive.

| Command | Description |
| --- | --- |
| `CREATE set_name;` | Create a new empty set |
| `INSERT set_name "value";` | Insert a string into a set |
| `PRINT_TREE set_name;` | Print the Trie structure (`*` marks end of word) |
| `CONTAINS set_name "value";` | Check whether a string exists in a set |
| `SEARCH set_name [WHERE query] [ASC \| DESC];` | List matching strings (default: all strings, `ASC`) |

### `WHERE` Queries

- `WHERE BETWEEN "from", "to"` — lexicographical range (inclusive)
- `WHERE MATCH "pattern"` — wildcard match (`*` = any characters, `?` = single character)
