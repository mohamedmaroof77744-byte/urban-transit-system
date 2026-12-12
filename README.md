# Urban Transit System

A console application for managing a city transit network: stations, trips,
tickets and booking queues. Written in C++17 using hand-written data structures
as part of a Data Structures & Algorithms course project.

## Features

| Menu | Feature |
|------|---------|
| 1–3  | Add stations and display them forward/backward (doubly linked list) |
| 4–6  | Add trips, search by ID, list sorted by ID (AVL tree) |
| 7–9  | Book tickets, board the next passenger, view the booking queue (priority queue) |
| 10–11 | Undo the last action and view action history (stack) |
| 12–13 | Sort trips by fare + time, or seats + fare (merge sort) |
| 14–15 | Filter tickets by trip ID or by status |

## Data structures

- **Doubly linked list** — station records with O(1) insert at the ends.
- **AVL tree** — trips keyed by ID, kept balanced for O(log n) search.
- **Queue / priority queue** — booking line in arrival order.
- **Stack** — undo history of actions.
- **Merge sort** — multi-key trip sorting.

## Build and run

Requires a C++17 compiler (tested with MinGW g++ 16.1).

```bash
g++ -std=c++17 -Wall -Wextra -o UrbanTransitSystem main.cpp
./UrbanTransitSystem
```

On Windows the program ships pre-built as `Main.exe` in the release assets.

## Project layout

```
main.cpp                 Menu loop and sample data
UrbanTransitSystem.h     Facade tying the modules together
Station.h                Station record
Trip.h                   Trip record
Ticket.h                Ticket record
DoublyLinkedList.h       Station list
AVLTree.h                Trip index sorted by ID
Queue.h                  Booking queue
Stack.h                  Undo history
TransitAnalytics.h       Sorting and reporting helpers
DESIGN.md                Full design document
```

## Design document

See [`DESIGN.md`](DESIGN.md) for the requirements, class diagrams, data
structure specifications, complexity tables and test plan.
