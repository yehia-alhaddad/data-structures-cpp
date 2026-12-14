# Data Structures & Algorithms in C++

A structured C++ codebase implementing core data structures, algorithmic exercises, and applied console systems.

## Repository Structure
``text
├── src/                   # Applied data-structure systems
│   ├── ArraySystem.cpp
│   ├── LinkedListSystem.cpp
│   ├── PriorityQueue.cpp
│   ├── InboxStack.cpp
│   ├── ActivityLogger.cpp
│   ├── ActivityNavigator.cpp
│   ├── CsvLoader.cpp
│   ├── RiskEngine.cpp
│   └── ...
├── exercises/             # 44 standalone data structure & algorithm implementations
│   ├── binarysearchtreeExample.cpp
│   ├── PriorityQueue.h
│   ├── parenthesesMatchingUsingStackArray.cpp
│   ├── parenthesesMatchingUsingStackLinkedList.cpp
│   └── ...
└── README.md
``

## Core Implementations
- **Linear Structures:** Dynamic arrays, singly & doubly linked lists, array/linked-list stacks, and priority queues
- **Trees & Searching:** Binary search trees, array-to-linked-list tree conversion, binary search, and linear search
- **Sorting & Parsing:** Bubble sort, insertion sort, CSV ingestion (`CsvLoader.cpp`), and balanced-parentheses matching

## Build & Run
``bash
g++ -std=c++17 src/main.cpp -o app
./app
``
