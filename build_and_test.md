# Build and Test Instructions

## g++ (GCC)
From the repository root:
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/main.cpp src/Library.cpp -o library_manager
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude tests/tests.cpp src/Library.cpp -o library_tests
./library_tests
./library_manager
```

## clang++
```bash
clang++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/main.cpp src/Library.cpp -o library_manager_clang
clang++ -std=c++17 -Wall -Wextra -pedantic -Iinclude tests/tests.cpp src/Library.cpp -o library_tests_clang
./library_tests_clang
```

Windows PowerShell: execute `.\\library_tests.exe` (or the generated executable name).

## Test cases
- Empty library and analytics
- Invalid/zero ID and empty title
- Add and duplicate ID rejection
- ID lookup and missing ID
- Case-insensitive title substring
- Borrow and already-borrowed rejection
- Return and already-available rejection
- Remove and missing record
- Save/load round-trip
