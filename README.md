# Final Project
This is the Final project repository where a working undirected, unweighted graph class is created with all the standard methods for a data structure of that type.

## Overview
This project implements a simple undirected, unweighted graph data structure in C++.
It provides a `Graph` class supporting vertex insertion/removal, edge insertion/removal, adjacency checks, depth-first search (DFS), breadth-first search (BFS), and utility routines for printing and clearing the graph. The test driver (`main.cpp`) exercises the API and includes a stress-test loop.

Key behaviors:
- Vertices store a small `Data` struct (id and string payload).
- Adjacency lists implemented with a linked list per vertex (`Node`).
- The code demonstrates typical graph operations and prints results to the console.

## Prerequisites
- A C++ compiler supporting C++17 (tested with `g++`). On Windows you can use MinGW, MSYS2, or Cygwin with g++ installed.
- Make sure `g++` is in your PATH.

## Build and run (PowerShell)
Open PowerShell and change to the project folder, then build both translation units so the linker can see `Graph` implementations:

```powershell
cd \final-project-Andresc06-main
g++ -std=c++17 main.cpp graph.cpp -o graph_test.exe
```

Alternatively compile and link in separate steps:

```powershell
g++ -std=c++17 -c main.cpp      # main.o
g++ -std=c++17 -c graph.cpp     # graph.o
g++ main.o graph.o -o graph_test.exe

Then run the program (PowerShell):

```powershell
& ".\graph_test.exe"
```

Notes:
- If you see linker errors like "undefined reference to `Graph::...`", check you compiled and linked `graph.cpp` together with `main.cpp`.

# Graph (C++) — Adjacency Lists, DFS & BFS

## Overview

This repository contains a C++ implementation of an undirected, unweighted graph using adjacency lists. It provides a `Graph` class with the usual operations (add/remove vertex, add/remove edge, adjacency checks) plus traversal algorithms (DFS and BFS), basic inspection utilities, and a test driver that exercises and stress-tests the implementation.

The README below is formatted like a data-science/machine-learning project README so it's easy to follow: it describes what the project does, how to build and run it, the layout, configuration options, expected outputs, and troubleshooting.

## What this project does

* Implements an adjacency-list based graph where each vertex stores a `Data` payload (id + string).
* Supports:
	- Vertex insertion (keeps vertices sorted by id), removal, and lookup.
	- Edge insertion/removal (undirected edges, stored in both directions).
	- Adjacency checks, `getNumVertices()`, `getNumEdges()`, and `isEmpty()`.
	- Depth-First Search (DFS) and Breadth-First Search (BFS) traversals with console output.
	- Utility functions for printing adjacency lists and clearing the graph.
* Includes a comprehensive test driver (`main.cpp`) that:
	- Generates test data, inserts vertices and edges, and prints results.
	- Demonstrates DFS/BFS, vertex/edge removal, id existence checks.
	- Runs a stress test loop to exercise high-volume insertions/removals.

## Structure

```
├── README.md
├── data.h          # Data and Node struct definitions (vertex payload, linked-list node)
├── graph.h         # Graph class declaration (public API)
├── graph.cpp       # Graph class implementation (adjacency list, DFS/BFS, utilities)
├── main.h          # Shared includes, macros (RMULTIPLIER, BUFFERSIZE, etc.)
└── main.cpp        # Test driver + stress tests
```

## ⚙️ Installation

### Dependencies

* A C++ compiler with C++17 support (g++ recommended/tested). On Windows you can use:
	- MinGW / MSYS2
	- Cygwin (g++)
	- Visual Studio (MSVC) — adapt compile flags if using MSVC

Make sure the compiler (`g++`) is in your PATH.

### Build & Run (PowerShell)

1. Open PowerShell and change to the project folder:

```powershell
cd "C:\Users\Andres\OneDrive - g.austincc.edu\Documents\ACC\IV\Programming Fundamentals III\final-project-Andresc06-main"
```

2. Build (single command):

```powershell
g++ -std=c++17 main.cpp graph.cpp -o graph_test.exe
```

3. Or build (separate compile/link):

```powershell
g++ -std=c++17 -c main.cpp      # produces main.o
g++ -std=c++17 -c graph.cpp     # produces graph.o
g++ main.o graph.o -o graph_test.exe
```

4. Run the program:

```powershell
& ".\graph_test.exe"
```

Notes:
- Use quotes around paths with spaces (OneDrive folders). The PowerShell call operator `&` is used to run the executable safely.
- If you get "undefined reference" or linker errors, ensure you compiled and linked `graph.cpp` together with `main.cpp`.

## Configuration

Small parameters are defined as macros in `main.h`. Quick pointers:

- `RMULTIPLIER` — how many times to repeat stress-test insertions (default 1000).
- `BUFFERSIZE` — buffer length used to create test strings.
- `MAXID`, `BASE`, `OFFSET` — control generated test data ranges and counts.

Modify `main.h` if you want to change test sizes or stress test intensity. For production or more controlled tests, replace the random data generator in `main.cpp` with deterministic test files.

## Results

Running the program prints a detailed sequence of operations to the console:

* Test data printed at start (IDs and strings).
* Messages for vertex/edge insertions and whether they succeeded.
* Count of vertices and edges at various stages.
* Adjacency list printouts showing connected vertices per vertex.
* DFS and BFS visits (console lines "Visited X").
* Vertex value retrievals.
* Edge/vertex removal results and stress-test summaries (success/fail counts).

There are no external files produced by default. If you want persistent output (CSV/logs), you can redirect console output to a file in PowerShell, e.g.:

```powershell
& ".\graph_test.exe" > run_output.txt
```

## Troubleshooting

* Undefined references to `Graph::...` — you likely compiled only `main.cpp`. Compile both `main.cpp` and `graph.cpp` together.
* Include errors — ensure headers use standard forms (`#include <string>`), and the compiler include paths are correct.
* Long path / spaces — quote paths in PowerShell commands.
* If using MSVC (Visual Studio) instead of g++, add both source files to a Visual Studio project and build.

## Author

* **Andres Contreras Alvarez**

## References

This assignment is based on typical data-structures coursework and uses no external datasets.

## 📜 License

This project is for **educational purposes only**. Not licensed for commercial use.

---
