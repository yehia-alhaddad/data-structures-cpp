# Data Structures & Algorithms in C++

A comprehensive C++ codebase implementing fundamental data structures, memory-safe linked structures, sorting/searching algorithms, and applied console systems.

## Applied Systems (`src/`)
- `ArraySystem.cpp` & `LinkedListSystem.cpp` — Comparative array-based and linked-list-based record management systems
- `PriorityQueue.cpp` & `InboxStack.cpp` / `outbox.cpp` — Priority scheduling and LIFO message stack implementations
- `ActivityLogger.cpp` & `ActivityNavigator.cpp` — Activity tracking and navigation
- `CsvLoader.cpp` & `RiskEngine.cpp` — Structured CSV ingestion and risk scoring logic

## Standalone Implementations (`exercises/`)
44 C++ files covering:
- **Linked Structures:** Singly & doubly linked lists (sorted insertion, tail pointers, keyword deletion)
- **Stacks & Queues:** Balanced parentheses matching (array & linked-list stacks), hospital priority queues
- **Trees:** Binary Search Tree (`binarysearchtreeExample.cpp`) and array-to-linked-list binary tree representation
- **Sorting & Searching:** Bubble sort, insertion sort, linear search, and binary search

## Build & Run
``bash
g++ -std=c++17 src/main.cpp -o app
./app
``

## Tech Stack
- C++ (Standard Library)