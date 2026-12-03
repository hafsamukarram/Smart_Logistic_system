# Smart Logistics & Route Optimization Engine

A menu-driven C++17 application developed as a Data Structures and Algorithms (DSA) project at FAST-NUCES. It simulates a delivery logistics system using a sample Karachi road network and custom data structures instead of STL containers.

## Features

- Register delivery vehicles and create regular or express orders.
- Dispatch orders by priority and assign vehicles based on weight capacity.
- Calculate optimal delivery routes using Dijkstra's algorithm.
- Check road connectivity using Breadth-First Search (BFS).
- View fleet status, registered orders and dispatch history.
- Undo dispatch operations.
- Save and load records using CSV files.

## Data Structures & Algorithms

| Data Structure / Algorithm | Application |
| --- | --- |
| Hash Table | Order and vehicle storage and lookup |
| Singly Linked List | Dispatch history and hash table buckets |
| Heap-Based Priority Queue | Priority scheduling and route computation |
| Stack | Undo dispatch operations |
| Weighted Undirected Graph | Road network representation |
| BFS | Destination reachability |
| Dijkstra's Algorithm | Shortest-path calculation |
| QuickSort | Standalone sorting implementation |

## Project Structure

```text
include/   # Data structures, models and engine headers
src/       # Application and logistics engine implementations
data/      # CSV records and data files
```

## Technologies Used

- C++17
- Object-Oriented Programming (OOP)
- Custom Data Structures
- CSV File Handling

## Getting Started

Compile the project using a C++17-compatible compiler:

```bash
g++ -std=c++17 src/*.cpp -Iinclude -o main
```

Run the application:

```bash
./main
```

For Windows, compile with `-o main.exe` and run `.\main.exe`.

The application starts with sample orders, vehicles and road connections.

## Team Members

- **Habib Faisal**
- **Muhammad Arif**
- **Hafsa Mukarram**

## Academic Information

**University:** FAST - National University of Computer and Emerging Sciences

**Course:** Data Structures and Algorithms (DSA)

**Project:** Smart Logistics & Route Optimization Engine

---
Developed as an academic project demonstrating practical applications of data structures and algorithms in logistics management.
