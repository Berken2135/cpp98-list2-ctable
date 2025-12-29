# cpp98-list2-ctable

A C++98 project built with CMake featuring a `CTable` implementation and a simple executable (`List2`) used as a demo/test harness.
The codebase is intentionally kept in C++98 to reinforce strong fundamentals and clean object-oriented structure.

---

## Highlights

- C++98 compatible (`CMAKE_CXX_STANDARD 98`)
- CMake build configuration
- Clear separation of interface and implementation (`CTable.h` / `CTable.cpp`)
- Small executable target for demonstration purposes

---

## Project Structure
├── CMakeLists.txt
├── main.cpp
├── CTable.h
└── CTable.cpp


## Build & Run

### Requirements
- CMake
- C++ compiler with C++98 support

### Build
```bash
mkdir build
cd build
cmake ..
cmake --build .
```