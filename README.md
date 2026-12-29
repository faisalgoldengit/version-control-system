# Version Control File System

An in-memory version control system in C++, made for a Data Structures and Algorithms course. Each file keeps a tree of versions that you can snapshot, roll back and branch from. The tree, hash table and heap are written from scratch.

## Run

```
g++ -std=c++17 -o Main Main.cpp && ./Main
```

Tests:

```
g++ -std=c++17 -o tests tests.cpp && ./tests
```

## Commands

Commands are case insensitive.

| Command | What it does |
|---|---|
| `CREATE <filename>` | Creates a file. Its root version (ID 0) is an empty snapshot |
| `READ <filename>` | Prints the content of the active version |
| `INSERT <filename> <content>` | Appends to the content |
| `UPDATE <filename> <content>` | Replaces the content |
| `SNAPSHOT <filename> <message>` | Marks the active version as a snapshot, so it can't be changed |
| `ROLLBACK <filename> [versionID]` | Makes that version active, or the parent if no ID is given |
| `HISTORY <filename>` | Lists the snapshots from the active version up to the root |
| `RECENT_FILES <num>` | Lists the most recently edited files (created, inserted or updated) |
| `BIGGEST_TREES <num>` | Lists the files with the most versions. Ties go to the older file |
| `EXIT` | Quits |

- A filename can't contain spaces. Content and messages can.
- Use a single space between the parts of a command.
- `INSERT` and `UPDATE` create a new version only if the active version is a snapshot. Otherwise they edit it in place.

## Example

```
CREATE F1
UPDATE F1 N C       creates version 1 with the content "N C"
SNAPSHOT F1 M       snapshots version 1 with the message "M"
RECENT_FILES 1      prints F1
EXIT
```

## Data structures

| Structure | Used for | Cost |
|---|---|---|
| Tree (`Tree.h`) | Versions of a file. Rolling back and editing starts a new branch | Rollback to parent: O(1). History: O(depth) |
| Array of versions (`File.h`) | Finding a version by its ID, since IDs are 0, 1, 2, ... | O(1) |
| Hash table with chaining (`HashMap.h`) | Finding a file by name. Doubles in size when full | O(1) average, O(n) worst case |
| Max-heap with a position table (`Heap.h`) | `RECENT_FILES` and `BIGGEST_TREES` | Update: O(log n) average. Top k: O(k log n) average |

## Limitations

- Everything is in memory, so files are lost on exit.
- Each version stores its full content, not just the changes. This keeps reads simple but uses more memory.
