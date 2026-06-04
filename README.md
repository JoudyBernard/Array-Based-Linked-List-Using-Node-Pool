# Array-Based Linked List Using Node Pool

## Project Overview

This project is a **C++ implementation of a linked list using a fixed-size array-based node pool**.

Instead of dynamically allocating memory using pointers and `new/delete`, the program manages nodes inside a preallocated array and simulates linked-list behavior through array indices.

The system demonstrates how memory pools work internally and provides a menu-driven interface for testing list operations.

---

## Key Features

### List Operations

- Insert elements at a specific index
- Delete elements from a specific index
- Search for values
- Display list contents
- Check whether the list is empty or full

---

### Node Pool Management

- Fixed-size memory pool
- Free-list allocation strategy
- Manual node allocation and deallocation
- Track used and available nodes
- Display internal node-pool status

---

## System Architecture

### NodePool Class

The `NodePool` class manages a fixed array of nodes.

Features:

- Allocates nodes using `newNode()`
- Returns nodes to the free list using `deleteNode()`
- Tracks free and used nodes
- Provides indexed access to nodes
- Simulates dynamic memory management without pointers

---

### Node Class

Represents a single node in the pool.

Attributes:

- Data value
- Next index

Each node stores the index of the next node, creating linked-list behavior inside an array.

---

### ArrayBasedList Class

Implements the linked list using the node pool.

Supports:

- Insertion
- Deletion
- Searching
- Displaying elements
- Deep copy through copy constructor and assignment operator

---

### Main Program

Provides a menu-driven interface allowing users to:

1. Insert values
2. Delete values
3. Search for values
4. Display list contents
5. View node-pool statistics
6. Exit the program

---

## System Logic Highlights

- Uses a fixed-capacity node pool (`CAPACITY = 10`)
- No dynamic memory allocation (`new` or `delete`)
- Free nodes are maintained through a free list
- Deleted nodes are automatically returned to the pool
- Internal node-pool status can be visualized after every operation
- Demonstrates memory management concepts used in operating systems and embedded systems

---

## File Structure

```text
DSProject/
│
├── main.cpp
├── ArrayBasedList.h
├── nodePool.h
└── README.md
```

---

## Authors

Joudy Bernard  
Dalia El Samad  
Mathew Tannous

---

## How to Run

### Compile

```bash
g++ main.cpp -o ArrayBasedList
```

### Run

```bash
./ArrayBasedList
```

---

## Sample Operations

- Insert a value at any valid index
- Delete a value from a specific index
- Search for an existing value
- View node pool allocation status
- Monitor free and used nodes

---

## Concepts Demonstrated

- Data Structures
- Linked Lists
- Array-Based Memory Simulation
- Memory Pools
- Free Lists
- Templates
- Copy Constructors
- Operator Overloading
- Manual Memory Management

## Authors
Joudy Bernard, Dalia Samad and Adriana Jneid
