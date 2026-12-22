# Library Management System

A menu-driven C++ console program for a small library. It manages books, members and borrowing requests using data structures written from scratch, without STL containers.

Team project (four students) for CS2014, Data Structures & Algorithms with C++, Umm Al-Qura University, 2026.

## Data structures

| Structure | Used for | How it works |
| --- | --- | --- |
| Hash table | Books | 11 slots, `id % 11`, linear probing, tombstones on delete |
| Dynamic array | Members | Starts at 4 and doubles when full |
| Circular queue | Borrowing requests | 6 places, first in, first out |

## Features

- Add, delete, search and display books
- Add, remove, search and display members
- Queue borrowing requests, process them in order, and return books
- Block deleting a borrowed book or removing a member who still has one
- Reject duplicate IDs, invalid IDs and non-numeric input

## Build and run

```bash
g++ -std=c++11 library_system.cpp -o library
./library
```

## Example: hash collisions

Books 10, 21, 32 and 43 all hash to slot 10, so linear probing places them in slots 10, 0, 1 and 2:

```text
Book 10 added at slot 10.
Book 21 added at slot 0.
Book 32 added at slot 1.
Book 43 added at slot 2.
```

## Limits

- Data is kept in memory and is lost when the program closes
- The hash table holds at most 11 books and does not resize
