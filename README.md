# C++ Library Manager — Capstone

A modular, menu-driven C++17 console application for managing a small book collection.

## Features
- Add and remove books with ID validation and duplicate prevention
- Search by ID and case-insensitive title substring
- List books sorted by ID
- Borrow and return with status checks
- Analytics: total, borrowed, available
- Save/load records using a local pipe-delimited text file
- Automated tests

## Structure
- `include/`: declarations and data model
- `src/`: implementation and application entry point
- `tests/`: tests
- `docs/`: build, test and demo guide

## Build
Using g++:
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/main.cpp src/Library.cpp -o library_manager
```
Using clang++:
```bash
clang++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/main.cpp src/Library.cpp -o library_manager
```
Run: `./library_manager` (Windows: `library_manager.exe`)

## Test
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude tests/tests.cpp src/Library.cpp -o library_tests
./library_tests
```
On Windows, run `library_tests.exe`.

## Data file
The application creates/uses `library_data.txt` in the current working directory. Each line stores:
`ID|Title|Author|Borrowed(0 or 1)`
Avoid using the pipe character `|` inside title or author fields.

## Test evidence
See `docs/test_evidence.md`. The test source can be rerun locally; evidence records successful compiler runs in the generation environment, not your machine.

## Demonstration
Follow `docs/demo_script.md` to record a 2–3 minute walkthrough.
