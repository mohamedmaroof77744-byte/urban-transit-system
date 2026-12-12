# Urban Transit, Route & Ticketing System
## Detailed Design Document (v1.0)

**Course:** Data Structures & Algorithms — Team Project
**Team size:** 7
**Document status:** Baseline design — approved for implementation
**Language:** C++17 · **Build:** CMake ≥ 3.16 · **Persistence:** CSV files
**Related documents:** `Report.md` (final report, ≥1000 words), `tests/` (unit tests)

---

## Table of Contents

1. [Project Overview](#1-project-overview)
2. [Requirements](#2-requirements)
3. [System Architecture](#3-system-architecture)
4. [Domain Model & Class Diagram](#4-domain-model--class-diagram)
5. [Custom Data Structures](#5-custom-data-structures)
6. [Algorithms](#6-algorithms)
7. [Detailed Class Specifications](#7-detailed-class-specifications)
8. [Data Files & Persistence](#8-data-files--persistence)
9. [User Interface Design](#9-user-interface-design)
10. [Validation & Error Handling](#10-validation--error-handling)
11. [Test Plan](#11-test-plan)
12. [Team Work Division & Interfaces](#12-team-work-division--interfaces)
13. [Implementation Timeline](#13-implementation-timeline)
14. [Coding Standards & Build](#14-coding-standards--build)
15. [Risks & Mitigations](#15-risks--mitigations)
16. [Report Outline](#16-report-outline)
17. [Appendix A — Sample Dataset](#appendix-a--sample-dataset)
18. [Appendix B — Glossary](#appendix-b--glossary)

---

## 1. Project Overview

### 1.1 Problem statement

A city transit authority operates a network of bus, tram and metro lines. Today, route
timetables, stop information and paper ticket sales are managed manually, which causes
duplicate routes, inconsistent fares and long queues at ticket counters. The authority
needs a single console application that stores the network, lets staff query and maintain
it, sells and validates tickets, and produces operational statistics.

### 1.2 Goals

| # | Goal | Success criterion |
|---|------|-------------------|
| G1 | Store the transit network reliably | Add/remove/search 1 000 routes and 5 000 stops without data loss |
| G2 | Answer passenger queries quickly | Route search and trip planning return in < 100 ms on the reference dataset |
| G3 | Apply fare rules consistently | Every ticket price is reproducible from the fare table |
| G4 | Serve ticket requests in order of priority | Priority queue returns the highest-priority request first, FIFO on ties |
| G5 | Demonstrate three custom data structures | Linked list, BST/AVL tree, priority queue implemented from scratch (no `std::list`, `std::map`, `std::priority_queue`) |
| G6 | Be maintainable by 7 people in parallel | Every module compiles against a frozen header contract |

### 1.3 Scope

**In scope**

- Route, stop, schedule and zone management (CRUD).
- Ticket catalogue (single, day, week, month), purchase, validation, refund.
- Passenger registry and boarding queue.
- Multi-criteria search and sorting of routes.
- Trip planning between two stops (fewest stops and fastest options).
- Daily/weekly statistics: ridership, revenue, top routes, load factor.
- Text-file persistence and reload.

**Out of scope**

- Real-time GPS tracking, payment gateway integration, network/multi-user access.
- Graphical interface (console only).
- Localisation beyond English.

### 1.4 Constraints and assumptions

- C1: The standard library is allowed for I/O, strings, `std::vector`, `std::sort` **only**
  in the sorting module. The three required structures are hand-written.
- C2: Data volumes: ≤ 500 routes, ≤ 5 000 stops, ≤ 20 000 tickets per run.
- C3: Single-user, single-process, offline.
- C4: Clock is the system clock; a "day" is a calendar date in local time.
- A1: All money is stored in integer **cents** to avoid floating-point rounding.
- A2: Times are stored as minutes after midnight (0–1439) and rendered as `HH:MM`.

---

## 2. Requirements

### 2.1 Functional requirements

| ID | Requirement | Priority |
|----|-------------|----------|
| FR-01 | Add a route with ID, name, transport mode, ordered stop list and per-segment travel minutes | Must |
| FR-02 | Remove a route by ID; removal also cancels its future departures | Must |
| FR-03 | Update route attributes (name, mode, stops, fare zone overrides) | Must |
| FR-04 | Search routes by ID, by name substring, by stop, and by zone | Must |
| FR-05 | List all stops of a route in travel order with cumulative minutes | Must |
| FR-06 | Add/remove stops in the global stop registry with zone and coordinates | Must |
| FR-07 | Sort routes by one or more criteria (name, fare, departure time, stop count, duration) | Must |
| FR-08 | Sell a ticket for a route and ticket type; compute price from zone span and type | Must |
| FR-09 | Validate a ticket at a stop; reject expired, wrong-zone or already-used tickets | Must |
| FR-10 | Refund a ticket within the refund window (default 24 h before first use) | Should |
| FR-11 | Register passengers and keep a boarding queue per departure | Must |
| FR-12 | Plan a trip between two stops: fewest stops and fastest journey | Should |
| FR-13 | Produce daily ridership, revenue, average load factor and top-5 routes | Should |
| FR-14 | Save all state to CSV and reload on start-up | Must |
| FR-15 | Console menu with numbered options, input validation and error messages | Must |

### 2.2 Non-functional requirements

| ID | Requirement |
|----|-------------|
| NFR-01 | No memory leaks (`-fsanitize=address` clean on the test suite) |
| NFR-02 | No use of forbidden STL containers for the three core structures |
| NFR-03 | All public functions documented with a one-line contract comment |
| NFR-04 | Deterministic output for identical input (stable sorting, stable tie-breaks) |
| NFR-05 | Graceful handling of malformed data files: report line number, skip line, continue |
| NFR-06 | Compiles warning-free with `-Wall -Wextra -Wpedantic` |

### 2.3 Use-case summary

```mermaid
flowchart LR
    Staff([Transit Staff]) --> UC1[Manage Routes]
    Staff --> UC2[Manage Stops]
    Staff --> UC3[View Statistics]
    Clerk([Ticket Clerk]) --> UC4[Sell Ticket]
    Clerk --> UC5[Validate / Refund Ticket]
    Passenger([Passenger]) --> UC6[Search Routes]
    Passenger --> UC7[Plan Trip]
    Passenger --> UC8[Join Boarding Queue]
    UC1 --> SYS[(Transit System)]
    UC2 --> SYS
    UC3 --> SYS
    UC4 --> SYS
    UC5 --> SYS
    UC6 --> SYS
    UC7 --> SYS
    UC8 --> SYS
```

---

## 3. System Architecture

### 3.1 Layering

The system uses a strict four-layer architecture. A layer may call only the layer directly
below it; this rule is what makes parallel development by 7 people possible.

```mermaid
flowchart TB
    subgraph L4["Layer 4 — Presentation"]
        MENU[ConsoleMenu]
        FMT[TableFormatter]
    end
    subgraph L3["Layer 3 — Application / Managers"]
        RM[RouteManager]
        SM[StopManager]
        TM[TicketManager]
        PM[PassengerManager]
        PLAN[TripPlanner]
        STAT[StatisticsService]
    end
    subgraph L2["Layer 2 — Domain Entities"]
        R[Route]
        S[Stop]
        SCH[Schedule / Departure]
        T[Ticket]
        P[Passenger]
        F[FareTable]
    end
    subgraph L1["Layer 1 — Data Structures"]
        RL[RouteList - doubly linked list]
        ST[StopTree - AVL tree]
        PQ[TicketQueue - priority queue]
        GR[StopGraph - adjacency list]
    end
    MENU --> RM & SM & TM & PM & PLAN & STAT
    RM --> RL
    SM --> ST
    TM --> PQ
    PM --> PQ
    PLAN --> GR
    STAT --> TM
    RM --> R
    TM --> T
    PLAN --> S
```

### 3.2 Module inventory

| Module | Files | Owner (see §12) | Responsibility |
|--------|-------|-----------------|----------------|
| Data structures | `src/data_structures/*` | M1 | `RouteList`, `StopTree`, `TicketQueue`, `StopGraph` |
| Entities | `src/entities/*` | M2 | Value objects, validation, serialisation |
| Managers | `src/managers/*` | M3 | CRUD orchestration, business rules |
| Sorting & search | `src/sorting/*` | M4 | Comparators, filtering, binary search helpers |
| Console UI | `src/ui/*` | M5 | Menus, prompts, tables, error text |
| Advanced features | `src/features/*` | M6 | `TripPlanner`, `FareTable`, `StatisticsService` |
| Integration & tests | `tests/*`, `main.cpp`, `Report.md` | M7 | Wiring, CI, report, acceptance tests |

### 3.3 Runtime flow — selling a ticket

```mermaid
sequenceDiagram
    actor C as Clerk
    participant UI as ConsoleMenu
    participant TM as TicketManager
    participant RM as RouteManager
    participant FT as FareTable
    participant PQ as TicketQueue
    participant LOG as TicketLog
    C->>UI: 4) Sell ticket
    UI->>TM: sell(passengerId, routeId, type, fromStop, toStop, now)
    TM->>RM: findRoute(routeId)
    RM-->>TM: Route*
    TM->>TM: validate stops belong to route & are ordered
    TM->>FT: price(zoneSpan, type, passengerCategory)
    FT-->>TM: priceCents
    TM->>PQ: enqueue(TicketRequest{priority, seq})
    TM->>LOG: append(ticket)
    TM-->>UI: Ticket (id, price, validFrom, validTo)
    UI-->>C: print ticket receipt
```

### 3.4 Design principles

1. **Single source of truth** — a `Stop` exists once in the `StopTree`; routes reference it by `stopId`.
2. **Ownership is explicit** — `RouteList` owns `Route` objects; managers never `new` entities directly.
3. **No global state** — one `TransitSystem` façade is created in `main` and passed by reference.
4. **Fail loudly in development, gracefully in production** — `assert` for invariants in debug builds, exceptions for user errors.

---

## 4. Domain Model & Class Diagram

```mermaid
classDiagram
    direction LR

    class TransitSystem {
        -RouteManager routes
        -StopManager stops
        -TicketManager tickets
        -PassengerManager passengers
        +load(dataDir)
        +save(dataDir)
        +run()
    }

    class Route {
        -int id
        -string name
        -TransportMode mode
        -int baseFareCents
        -vector~int~ stopIds
        -vector~int~ segmentMinutes
        +durationMinutes() int
        +zoneSpan() int
        +containsStop(int) bool
        +stopIndex(int) int
    }

    class Stop {
        -int id
        -string name
        -Zone zone
        -double lat
        -double lon
        +isValid() bool
    }

    class Departure {
        -int routeId
        -int departureMinute
        -int capacity
        -int booked
    }

    class Ticket {
        -int id
        -int passengerId
        -int routeId
        -TicketType type
        -int fromStopId
        -int toStopId
        -int priceCents
        -time_t purchasedAt
        -time_t validFrom
        -time_t validTo
        -TicketState state
        +isValidAt(time_t) bool
        +validate(int stopId, time_t) bool
    }

    class Passenger {
        -int id
        -string fullName
        -PassengerCategory category
        -string email
        +discountPercent() int
    }

    class TicketRequest {
        +int ticketId
        +int priority
        +long sequence
    }

    class FareTable {
        -map~TicketType,int~ basePrice
        +price(zoneSpan, type, category) int
    }

    TransitSystem "1" *-- "1" RouteManager
    TransitSystem "1" *-- "1" StopManager
    TransitSystem "1" *-- "1" TicketManager
    TransitSystem "1" *-- "1" PassengerManager
    RouteManager "1" o-- "0..*" Route
    RouteManager "1" o-- "0..*" Departure
    Route "0..*" --> "1..*" Stop : references by id
    TicketManager "1" o-- "0..*" Ticket
    Ticket --> Passenger
    Ticket --> Route
    TicketQueue "1" o-- "0..*" TicketRequest
    TicketManager "1" --> "1" FareTable
```

### 4.1 Enumerations

```cpp
enum class TransportMode { BUS, TRAM, METRO, FERRY };
enum class Zone { ZONE_A = 1, ZONE_B = 2, ZONE_C = 3 };
enum class TicketType { SINGLE, DAY_PASS, WEEK_PASS, MONTH_PASS };
enum class PassengerCategory { ADULT, STUDENT, SENIOR, CHILD };
enum class TicketState { ISSUED, ACTIVE, USED, EXPIRED, REFUNDED, CANCELLED };
```

`TicketState` transitions:

```mermaid
stateDiagram-v2
    [*] --> ISSUED : sell()
    ISSUED --> ACTIVE : validate() first use
    ACTIVE --> USED : single ticket consumed
    ISSUED --> REFUNDED : refund() within window
    ISSUED --> EXPIRED : validTo passed
    ACTIVE --> EXPIRED : validTo passed
    ISSUED --> CANCELLED : route removed
    REFUNDED --> [*]
    USED --> [*]
    EXPIRED --> [*]
    CANCELLED --> [*]
```

---

## 5. Custom Data Structures

Three structures are required by the assignment. A fourth (`StopGraph`) is added because
trip planning needs adjacency; it is a plain adjacency list built from the routes.

### 5.1 `RouteList` — doubly linked list (Requirement DS-1)

**Why a linked list.** Routes are inserted and removed frequently while the timetable is
being edited, and staff browse them sequentially. A doubly linked list gives O(1)
insert/remove at a known node, O(1) backward traversal, and needs no capacity planning.

**ADT**

```cpp
class RouteList {
public:
    RouteList();
    ~RouteList();
    RouteList(const RouteList&) = delete;             // non-copyable: owns nodes
    RouteList& operator=(const RouteList&) = delete;

    void   pushBack(Route route);                     // O(1)
    void   pushFront(Route route);                    // O(1)
    bool   insertAfter(int routeId, Route route);     // O(n) find + O(1) link
    bool   remove(int routeId);                       // O(n) find + O(1) unlink
    Route* find(int routeId);                         // O(n)
    const Route* find(int routeId) const;
    bool   contains(int routeId) const;
    std::size_t size() const noexcept;
    bool   empty() const noexcept;
    void   clear() noexcept;

    // Iteration without exposing Node
    class Iterator { /* forward */ };
    Iterator begin(); Iterator end();
};
```

**Node layout**

```cpp
struct RouteNode {
    Route      data;
    RouteNode* prev = nullptr;
    RouteNode* next = nullptr;
};
```

**Invariants** (asserted in debug builds)

- I1: `head->prev == nullptr`, `tail->next == nullptr`.
- I2: for every node `n`, `n->next->prev == n` and `n->prev->next == n`.
- I3: `count` equals the number of reachable nodes.
- I4: route IDs are unique.

**Complexity**

| Operation | Time | Space |
|-----------|------|-------|
| `pushBack` / `pushFront` | O(1) | O(1) |
| `remove(id)` | O(n) | O(1) |
| `find(id)` | O(n) | O(1) |
| `insertAfter(id, r)` | O(n) | O(1) |
| traversal | O(n) | O(1) |

**Edge cases to test:** empty list, single element, remove head, remove tail, remove missing
id, insert after tail, self-assignment avoided by deleted copy.

---

### 5.2 `StopTree` — AVL tree keyed by stop ID (Requirement DS-2)

**Why a balanced BST.** Stops are looked up by ID on nearly every operation (ticket
validation, trip planning, import). A plain BST degrades to O(n) when IDs arrive sorted
(very common when importing CSV). An AVL tree keeps height ≤ 1.44·log₂(n), guaranteeing
O(log n) search, insert and delete, and supports ordered range queries such as
"all stops in zone B with ID between 100 and 200".

**ADT**

```cpp
class StopTree {
public:
    StopTree();
    ~StopTree();
    StopTree(const StopTree&) = delete;
    StopTree& operator=(const StopTree&) = delete;

    bool  insert(const Stop& stop);        // false if id exists   O(log n)
    bool  remove(int stopId);              // O(log n)
    Stop* find(int stopId);                // O(log n)
    const Stop* find(int stopId) const;
    bool  contains(int stopId) const;

    // Ordered traversal
    template <class Fn> void inOrder(Fn fn) const;     // ascending id
    std::vector<const Stop*> inRange(int lo, int hi) const; // O(log n + k)
    std::vector<const Stop*> inZone(Zone z) const;          // O(n)

    int   height() const;                  // for tests / demo
    std::size_t size() const noexcept;
    bool  validate() const;                // checks AVL invariants, used in tests
};
```

**Node layout**

```cpp
struct StopNode {
    Stop       data;
    StopNode*  left  = nullptr;
    StopNode*  right = nullptr;
    int        height = 1;                 // leaf = 1
};
```

**Rotations.** Four cases, implemented as two primitives:

```
        z              y                 z                y
       / \            / \               / \              / \
      y   T4   -->   x   z     and     T1  y     -->    z   x
     / \            / \ / \               / \          / \ / \
    x   T3         T1 T2 T3 T4           x   T4       T1 T2 T3 T4
   / \                                  / \
  T1 T2                                T2 T3
   rightRotate(z)                       leftRotate(z)
```

**Balance factor** `bf(n) = height(n->left) - height(n->right)`; rebalance when `|bf| > 1`.

**Complexity**

| Operation | Time | Space |
|-----------|------|-------|
| `insert` / `remove` / `find` | O(log n) | O(1) |
| `inOrder` | O(n) | O(1) |
| `inRange` | O(log n + k) | O(k) |
| build from sorted input | O(n log n) | O(n) |

**Edge cases to test:** insert duplicate id, delete leaf, delete node with one child,
delete node with two children, delete root, delete missing id, insert 1..1000 ascending
and confirm `height() ≤ 1.44·log₂(1000) ≈ 14`, `validate()` after every operation.

---

### 5.3 `TicketQueue` — binary min-heap priority queue (Requirement DS-3)

**Why a priority queue.** Ticket requests are not served strictly first-come-first-served:
accessibility requests, pre-booked groups and staff requests carry a priority. The queue
must always return the highest priority in O(log n) while preserving arrival order among
equal priorities (stability), which a binary heap with a sequence counter provides.

**Priority rule**

```
priority = 100 * requestClass          // ACCESSIBLE=3, GROUP=2, PREBOOKED=1, WALK_IN=0
         + min(99, waitingMinutes)     // ageing: prevents starvation
```

Tie-break: smaller `sequence` (earlier arrival) wins. This is a **min-heap** on the tuple
`(priority desc, sequence asc)`, i.e. comparator returns `a` before `b` if
`a.priority > b.priority`, or priorities equal and `a.sequence < b.sequence`.

**ADT**

```cpp
struct TicketRequest {
    int   ticketId;
    int   passengerId;
    int   routeId;
    int   priority;      // higher = more urgent
    long  sequence;      // monotonic arrival counter
    std::time_t enqueuedAt;
};

class TicketQueue {
public:
    explicit TicketQueue(std::size_t initialCapacity = 16);
    ~TicketQueue();

    void        push(const TicketRequest& r);   // O(log n), grows by 2x
    TicketRequest pop();                        // O(log n); throws if empty
    const TicketRequest& peek() const;          // O(1)
    bool        empty() const noexcept;
    std::size_t size() const noexcept;
    void        clear() noexcept;

    // Bulk-build in O(n) — used when loading a saved queue
    void buildHeap(std::vector<TicketRequest> items);

    bool isHeap() const;                        // invariant check for tests
};
```

**Heap algorithms**

- `push`: append at `size`, then `siftUp` while parent has lower priority.
- `pop`: move last element to root, shrink, then `siftDown` choosing the better child.
- `buildHeap`: Floyd's method, `siftDown` from `n/2-1` down to 0.

**Complexity**

| Operation | Time | Space |
|-----------|------|-------|
| `push` | O(log n) amortised | O(1) amortised |
| `pop` | O(log n) | O(1) |
| `peek` | O(1) | O(1) |
| `buildHeap` | O(n) | O(1) |

**Edge cases to test:** pop from empty (must throw), single element, all-equal priorities
(FIFO order preserved), 10 000 random priorities popped in non-increasing order,
`isHeap()` true after every operation.

---

### 5.4 `StopGraph` — adjacency list (supporting structure)

Built on demand from `RouteList`. Vertices are stop IDs; each edge is
`(toStopId, minutes, routeId)`.

```cpp
struct Edge { int toStopId; int minutes; int routeId; };

class StopGraph {
public:
    void rebuild(const RouteList& routes);              // O(V + E)
    const std::vector<Edge>& neighbours(int stopId) const;
    bool hasStop(int stopId) const;
    std::size_t vertexCount() const;
    std::size_t edgeCount() const;
};
```

Stored as `std::unordered_map<int, std::vector<Edge>>` because the assignment only forbids
STL for the three core structures; this is an auxiliary index, and its O(1) average lookup
keeps Dijkstra simple. If the course forbids it too, replace with `std::vector<std::vector<Edge>>`
plus an ID→index map built once — same complexity, documented in §15 as a fallback.

---

## 6. Algorithms

### 6.1 Route search (multi-key)

Search accepts any combination of filters:

```cpp
struct RouteFilter {
    std::optional<int>            id;
    std::optional<std::string>    nameContains;   // case-insensitive
    std::optional<int>            stopId;
    std::optional<Zone>           zone;
    std::optional<TransportMode>  mode;
    std::optional<int>            maxFareCents;
};
```

Implementation: single pass over `RouteList`, AND-combining active predicates.
O(n·m) where m is average stops per route (needed for `stopId`/`zone`).

**Optimisation for ID search:** if only `id` is set, short-circuit to `find(id)` — O(n)
on the list; if the team later adds an ID index, O(1).

### 6.2 Multi-criteria sorting

Sorting is **lexicographic**: criteria are applied in the order the user lists them, and
ties fall through to the next criterion. A final tie-break on `routeId` guarantees a
deterministic order.

```cpp
enum class SortKey { NAME, FARE, DEPARTURE, STOP_COUNT, DURATION, ZONE_SPAN };

struct SortCriterion { SortKey key; bool ascending; };

class MultiCriteriaSorter {
public:
    static void sortRoutes(std::vector<const Route*>& out,
                           const std::vector<SortCriterion>& criteria);
    static bool less(const Route& a, const Route& b,
                     const std::vector<SortCriterion>& criteria);
};
```

Reference implementation:

```cpp
bool MultiCriteriaSorter::less(const Route& a, const Route& b,
                               const std::vector<SortCriterion>& crit) {
    for (const auto& c : crit) {
        int cmp = 0;
        switch (c.key) {
            case SortKey::NAME:        cmp = a.name().compare(b.name()); break;
            case SortKey::FARE:        cmp = cmp3(a.baseFareCents(), b.baseFareCents()); break;
            case SortKey::DEPARTURE:   cmp = cmp3(a.firstDeparture(), b.firstDeparture()); break;
            case SortKey::STOP_COUNT:  cmp = cmp3(a.stopCount(), b.stopCount()); break;
            case SortKey::DURATION:    cmp = cmp3(a.durationMinutes(), b.durationMinutes()); break;
            case SortKey::ZONE_SPAN:   cmp = cmp3(a.zoneSpan(), b.zoneSpan()); break;
        }
        if (cmp != 0) return c.ascending ? cmp < 0 : cmp > 0;
    }
    return a.id() < b.id();          // stable, deterministic tie-break
}
```

Complexity: O(k·n log n) for k criteria. Sorting must be **stable** when the caller asks
for it; `std::stable_sort` is permitted in this module only.

### 6.3 Fare calculation

Fares are zone-based with a passenger discount and a ticket-type multiplier.

```
zoneSpan      = max(zone of stops on ticket) - min(zone of stops on ticket) + 1
basePrice     = FareTable.basePrice(type)                    // cents
zoneSurcharge = (zoneSpan - 1) * ZONE_STEP_CENTS             // ZONE_STEP_CENTS = 150
raw           = basePrice + zoneSurcharge
discounted    = round(raw * (100 - categoryDiscount) / 100)  // integer maths
final         = max(discounted, MIN_FARE_CENTS)              // floor, e.g. 100
```

| Ticket type | Base (cents) | Validity |
|-------------|--------------|----------|
| SINGLE | 250 | 90 min from first validation, one journey |
| DAY_PASS | 700 | until 23:59 of purchase day |
| WEEK_PASS | 3 200 | 7 × 24 h from purchase |
| MONTH_PASS | 11 000 | 30 × 24 h from purchase |

| Category | Discount |
|----------|----------|
| ADULT | 0 % |
| STUDENT | 25 % |
| SENIOR | 50 % |
| CHILD (≤ 12) | 100 % (free, still issued for counting) |

All arithmetic is integer; `round` uses `(a*b + 50) / 100` to avoid banker's rounding
surprises. Property test: price is monotonic non-decreasing in `zoneSpan` and never
negative.

### 6.4 Trip planning

Two objectives, user-selectable:

1. **Fewest stops** — BFS on `StopGraph`, each edge cost 1.
2. **Fastest journey** — Dijkstra with edge weight `minutes + DWELL_MINUTES` (default 1).

```cpp
struct JourneyLeg { int routeId; int fromStopId; int toStopId; int minutes; };
struct Journey {
    std::vector<JourneyLeg> legs;
    int totalMinutes = 0;
    int stopCount    = 0;
    int transfers    = 0;
    int fareCents    = 0;
};
std::optional<Journey> plan(int fromStopId, int toStopId, PlanObjective obj) const;
```

Dijkstra outline (binary heap reused from `TicketQueue` logic via a small
`MinHeap<std::pair<int,int>>` template, or a simple O(V²) scan for ≤ 5 000 vertices —
documented choice: O(V²) is simpler and fast enough at this scale; use the heap version
if profiling shows a need).

```
dist[from] = 0; prev[from] = none
while unvisited non-empty:
    u = unvisited vertex with smallest dist        // O(V) scan
    if u == to: break
    for each edge (u -> v, w):
        if dist[u] + w < dist[v]:
            dist[v] = dist[u] + w; prev[v] = (u, routeId)
reconstruct path from to back to from; group consecutive edges by routeId into legs
```

Transfers are counted as `number of distinct routeIds in the path - 1`; a transfer
surcharge may be added to the fare (configuration flag, default off).

Complexity: O(V² + E) with the scan; O((V+E) log V) with a heap.

### 6.5 Ticket validation

```
validate(ticketId, stopId, now):
    t = tickets.find(ticketId)                  # O(1) via hash index
    if t is null                  -> reject "unknown ticket"
    if t.state in {REFUNDED, CANCELLED} -> reject "ticket not active"
    if now > t.validTo            -> t.state = EXPIRED; reject "expired"
    if stop not on t.route        -> reject "wrong stop"
    if stop outside ticket zone span -> reject "outside purchased zones"
    if t.type == SINGLE and t.state == USED -> reject "already used"
    if t.state == ISSUED: t.state = ACTIVE; t.validFrom = now
    if t.type == SINGLE: t.state = USED
    return accept
```

### 6.6 Statistics

Single pass over the day's ticket log:

| Metric | Definition |
|--------|------------|
| Ridership | count of tickets with `state ∈ {ACTIVE, USED}` and purchase date = day |
| Revenue | Σ `priceCents` of non-refunded tickets |
| Average fare | revenue / ridership (0 if ridership = 0) |
| Top routes | routes sorted by ticket count, top 5 |
| Load factor | Σ booked / Σ capacity over departures of the day |
| Refund rate | refunded / issued |

Output as an aligned table plus a small ASCII bar chart (20 columns = 100 %).

---

## 7. Detailed Class Specifications

### 7.1 `Stop`

| Attribute | Type | Rule |
|-----------|------|------|
| `id` | int | > 0, unique |
| `name` | string | 2–60 chars, trimmed, non-empty |
| `zone` | Zone | A/B/C |
| `lat` | double | −90…90 |
| `lon` | double | −180…180 |

```cpp
class Stop {
public:
    Stop(int id, std::string name, Zone zone, double lat, double lon);
    int id() const noexcept;
    const std::string& name() const noexcept;
    Zone zone() const noexcept;
    double latitude() const noexcept;
    double longitude() const noexcept;
    bool isValid() const noexcept;                  // all rules above
    std::string toCsv() const;
    static std::optional<Stop> fromCsv(const std::string& line, std::string& err);
    bool operator==(const Stop&) const noexcept;    // by id
};
```

### 7.2 `Route`

| Attribute | Type | Rule |
|-----------|------|------|
| `id` | int | > 0, unique |
| `name` | string | 2–60 chars |
| `mode` | TransportMode | enum |
| `baseFareCents` | int | 0…100 000 |
| `stopIds` | vector<int> | ≥ 2 entries, no duplicates, all exist in `StopTree` |
| `segmentMinutes` | vector<int> | size = `stopIds.size() - 1`, each 1…120 |
| `departures` | vector<int> | minutes after midnight, strictly increasing |

Derived: `durationMinutes()` = Σ `segmentMinutes`; `stopCount()` = `stopIds.size()`;
`zoneSpan()` needs the `StopTree`, so it is computed by `RouteManager` and cached.

**Validation performed on construction** (throws `ValidationError` with a message naming
the offending field):

- `stopIds.size() >= 2` and `segmentMinutes.size() == stopIds.size() - 1`.
- No duplicate stop IDs; `id > 0`.
- Departures sorted and within `[0, 1439]`.

### 7.3 `Ticket`

Immutable after issue except for `state`, `validFrom`, `validTo` (set at first use for
single tickets).

```cpp
class Ticket {
public:
    Ticket(int id, int passengerId, int routeId, TicketType type,
           int fromStopId, int toStopId, int priceCents,
           std::time_t purchasedAt, std::time_t validFrom, std::time_t validTo);
    int id() const noexcept;
    TicketState state() const noexcept;
    void setState(TicketState s);
    bool isValidAt(std::time_t now) const noexcept;
    bool coversStop(int stopId, const Route& r) const;   // zone-span check
    std::string toCsv() const;
    static std::optional<Ticket> fromCsv(const std::string& line, std::string& err);
};
```

### 7.4 `Passenger`

| Attribute | Rule |
|-----------|------|
| `id` | > 0, unique |
| `fullName` | 2–80 chars, letters/space/hyphen/apostrophe |
| `email` | contains exactly one `@`, non-empty local and domain parts |
| `category` | ADULT / STUDENT / SENIOR / CHILD |
| `dateOfBirth` | required for STUDENT/CHILD/SENIOR; CHILD ⇒ age ≤ 12 |

`discountPercent()` returns the table value from §6.3.

### 7.5 Managers — public contracts (frozen for parallel work)

```cpp
class RouteManager {
public:
    RouteManager(RouteList& routes, StopTree& stops);
    int   addRoute(const Route& r);                    // throws ValidationError
    bool  removeRoute(int id);
    bool  updateRoute(int id, const Route& r);
    Route* findRoute(int id);
    std::vector<const Route*> search(const RouteFilter& f) const;
    std::vector<const Route*> sorted(const std::vector<SortCriterion>& c) const;
    std::vector<const Stop*>  stopsOf(int routeId) const;   // travel order
};

class StopManager {
public:
    StopManager(StopTree& stops);
    bool addStop(const Stop& s);
    bool removeStop(int id);                 // fails if referenced by a route
    Stop* findStop(int id);
    std::vector<const Stop*> inZone(Zone z) const;
};

class TicketManager {
public:
    TicketManager(RouteManager& routes, StopManager& stops,
                  TicketQueue& queue, const FareTable& fares);
    Ticket sell(int passengerId, int routeId, TicketType type,
                int fromStopId, int toStopId, std::time_t now);
    bool   validate(int ticketId, int stopId, std::time_t now, std::string& reason);
    bool   refund(int ticketId, std::time_t now);
    const Ticket* find(int ticketId) const;
    void   cancelForRoute(int routeId);
};

class PassengerManager {
public:
    int  addPassenger(const Passenger& p);   // throws ValidationError
    bool removePassenger(int id);
    Passenger* find(int id);
};
```

### 7.6 `TransitSystem` façade

```cpp
class TransitSystem {
public:
    explicit TransitSystem(std::string dataDir);
    void load();                 // reads stops.csv, routes.csv, passengers.csv, tickets.csv
    void save() const;           // atomic: write *.tmp then rename
    void run();                  // enters ConsoleMenu loop
private:
    std::string      dataDir_;
    StopTree         stops_;
    RouteList        routes_;
    TicketQueue      queue_;
    FareTable        fares_;
    StopManager      stopMgr_;
    RouteManager     routeMgr_;
    PassengerManager passengerMgr_;
    TicketManager    ticketMgr_;
};
```

Construction order matters: `stops_` → `routes_` → managers that reference them. This is
the one place M7 must get right; a wrong order means dangling references.

---

## 8. Data Files & Persistence

All files live in `data/`. Format is UTF-8 CSV with a header row, `,` separator, no quoted
fields (names are validated to exclude commas). Loader rules: trim whitespace, skip blank
lines and lines starting with `#`, on error print `stops.csv:17: bad zone 'D'` and continue.

### 8.1 `stops.csv`

```
id,name,zone,lat,lon
101,Central Station,A,52.5200,13.4050
102,Museum Island,A,52.5169,13.4010
103,River Park,B,52.5100,13.3900
```

### 8.2 `routes.csv`

`stopIds` and `segmentMinutes` use `|` as the inner separator.

```
id,name,mode,baseFareCents,stopIds,segmentMinutes,departures
1,Metro Line 1,METRO,250,101|102|103,4|6,360|420|480
2,Riverside Tram,TRAM,200,103|102,9,375|435
```

### 8.3 `passengers.csv`

```
id,fullName,category,email,dob
1,Ada Lovelace,ADULT,ada@example.com,1990-12-10
2,Sam Rivera,STUDENT,sam@example.com,2004-03-02
```

### 8.4 `tickets.csv`

```
id,passengerId,routeId,type,fromStopId,toStopId,priceCents,purchasedAt,validFrom,validTo,state
1,1,1,SINGLE,101,103,550,2026-11-30T08:12:00,0,0,ISSUED
```

`0` timestamps mean "not yet started". Times are ISO-8601 local, parsed with
`std::get_time`.

### 8.5 Save strategy

Write to `<file>.tmp`, `fsync`-equivalent flush, then `std::filesystem::rename`. If the
process dies mid-save, the previous good file survives. Save happens on menu exit and after
every mutating command when "autosave" is on (default on).

---

## 9. User Interface Design

### 9.1 Main menu

```
==============================================
   URBAN TRANSIT SYSTEM  —  Main Menu
   Routes: 12   Stops: 47   Tickets today: 38
==============================================
 1) Routes      (add / remove / update / list / search / sort)
 2) Stops       (add / remove / list by zone / find)
 3) Passengers  (register / find / remove)
 4) Tickets     (sell / validate / refund / boarding queue)
 5) Trip planner (fewest stops / fastest)
 6) Statistics  (daily report / top routes / load factor)
 7) Data        (save / reload / import sample data)
 0) Exit
Choice:
```

### 9.2 Example: sorted route table

```
Sort by (comma list, e.g. fare-,name+): fare-,departure+
+----+------------------+--------+--------+-------+-------+----------+----------+
| ID | Name             | Mode   | Stops  | Zones | Min   | Fare     | 1st Dep  |
+----+------------------+--------+--------+-------+-------+----------+----------+
|  2 | Riverside Tram   | TRAM   |      2 | 2     |     9 | EUR 2.00 |    06:15 |
|  1 | Metro Line 1     | METRO  |      3 | 3     |    10 | EUR 2.50 |    06:00 |
|  7 | Airport Express  | BUS    |      5 | 3     |    28 | EUR 4.50 |    05:30 |
+----+------------------+--------+--------+-------+-------+----------+----------+
```

Conventions: `+` = ascending, `-` = descending; `HH:MM` for times; `EUR x.xx` for money;
column widths computed from content with a hard cap of 28 characters plus `…`.

### 9.3 Input rules

- Numeric prompts re-ask on non-numeric input, showing the accepted range.
- `b` = back, `q` = quit at any prompt; `?` prints the current screen's help.
- Every list screen ends with the count and the active filter.
- Destructive actions require `yes` confirmation.

---

## 10. Validation & Error Handling

### 10.1 Exception hierarchy

```cpp
class TransitError : public std::runtime_error { using std::runtime_error::runtime_error; };
class ValidationError : public TransitError {};   // bad user input / bad data
class NotFoundError   : public TransitError {};   // missing id
class ConflictError   : public TransitError {};   // duplicate id, stop in use
class DataFileError   : public TransitError {};   // unreadable / malformed file
```

The menu layer catches `TransitError` and prints `Error: <what()>`; `main` catches
everything else, prints the message and returns `EXIT_FAILURE`.

### 10.2 Validation matrix

| Field | Rule | Message |
|-------|------|---------|
| Route ID | positive, unused | `Route ID must be positive` / `Route 12 already exists` |
| Stop list | ≥ 2, unique, all exist | `Route needs at least 2 stops` / `Unknown stop 999` |
| Segment minutes | size matches, 1…120 | `Segment 3 must be 1–120 minutes` |
| Departures | sorted, 0…1439 | `Departures must be in ascending order` |
| Ticket zone | stops inside route | `Stop 105 is not on route 1` |
| Email | one `@` | `Invalid email address` |
| Child age | ≤ 12 | `Child fare requires age 12 or under` |
| Refund | ≥ 24 h before validFrom and unused | `Refund window has passed` |

### 10.3 Defensive rules

- Every pointer returned by `find*` may be `nullptr`; callers must check.
- Managers never keep raw pointers across calls that mutate the owning container
  (documented in each header).
- No `using namespace std;` in headers.
- `-Werror` in CI, `NDEBUG` off in tests so `assert` invariants run.

---

## 11. Test Plan

Framework: a 40-line header-only `tests/test_framework.h` (`CHECK`, `CHECK_THROWS`,
`RUN_TEST`) to avoid external dependencies. Every test file is a separate executable.

### 11.1 Unit tests

| ID | Target | Case | Expected |
|----|--------|------|----------|
| T-01 | RouteList | push 3, remove middle, iterate | order 1,3; size 2 |
| T-02 | RouteList | remove head / tail / missing | correct links; `false` for missing |
| T-03 | RouteList | 10 000 pushBack + clear | size 0, no leak under ASan |
| T-04 | StopTree | insert 1..1000 ascending | `height() ≤ 14`, `validate()` |
| T-05 | StopTree | delete leaf / one child / two children / root | `validate()` after each |
| T-06 | StopTree | duplicate insert | returns `false`, size unchanged |
| T-07 | StopTree | `inRange(200,400)` | 201 elements, ascending |
| T-08 | TicketQueue | push 1000 random, pop all | non-increasing priority; FIFO on ties |
| T-09 | TicketQueue | pop empty | throws `std::underflow_error` |
| T-10 | TicketQueue | `buildHeap` then `isHeap()` | true |
| T-11 | FareTable | zoneSpan 1..3 × 4 types × 4 categories | matches table exactly |
| T-12 | FareTable | monotonicity property over 1 000 random inputs | non-decreasing |
| T-13 | Route | 1 stop, duplicate stops, wrong segment count | throws `ValidationError` |
| T-14 | TicketManager | sell → validate → validate again (SINGLE) | second rejected `already used` |
| T-15 | TicketManager | validate after `validTo` | rejected `expired`, state EXPIRED |
| T-16 | TicketManager | refund unused within window / after window | `true` / `false` |
| T-17 | TripPlanner | direct route | 0 transfers, correct minutes |
| T-18 | TripPlanner | 2-transfer path vs 1-transfer slower path | fastest picks by minutes, fewest picks by stops |
| T-19 | TripPlanner | unreachable stop | `std::nullopt` |
| T-20 | Sorter | 3 criteria with ties | matches hand-computed order |
| T-21 | Persistence | save → clear → load | deep equality on all collections |
| T-22 | Persistence | malformed line 3 | error names file and line, other rows loaded |

### 11.2 Integration / acceptance tests

| ID | Scenario |
|----|----------|
| A-01 | Fresh start → import sample data → list routes → sell 3 tickets → daily report shows revenue 3× fare |
| A-02 | Add route with unknown stop → error, route count unchanged |
| A-03 | Remove route that has issued tickets → tickets become CANCELLED, report excludes them from revenue |
| A-04 | Plan trip across 3 routes with 2 transfers → legs sum to total minutes |
| A-05 | Queue: 5 requests with mixed priorities → service order matches priority then arrival |
| A-06 | Kill and restart → all data restored |

### 11.3 Performance targets (reference dataset: 500 routes, 5 000 stops)

| Operation | Target |
|-----------|--------|
| Load all CSV | < 300 ms |
| `find` stop | < 1 µs |
| Sort 500 routes by 3 criteria | < 5 ms |
| Dijkstra over 5 000 vertices | < 50 ms |
| Sell 10 000 tickets | < 200 ms |

### 11.4 Test data generators

`tests/gen_data.cpp` produces deterministic pseudo-random data from a fixed seed, so
failures are reproducible. It writes to `data/generated/` and is not committed.

---

## 12. Team Work Division & Interfaces

### 12.1 Ownership matrix

| Member | Role | Owns (files) | Delivers by |
|--------|------|--------------|-------------|
| **M1** | Data structures | `src/data_structures/{route_list,stop_tree,ticket_queue,stop_graph}.{h,cpp}`, `tests/test_structures.cpp` | Week 2 |
| **M2** | Entities & validation | `src/entities/{stop,route,ticket,passenger,fare_table}.{h,cpp}`, `tests/test_entities.cpp` | Week 2 |
| **M3** | Managers / business logic | `src/managers/{route,stop,ticket,passenger}_manager.{h,cpp}`, `tests/test_managers.cpp` | Week 4 |
| **M4** | Sorting & search | `src/sorting/{comparators,multi_criteria_sorter,route_filter}.{h,cpp}`, `tests/test_sorting.cpp` | Week 3 |
| **M5** | Console UI | `src/ui/{console_menu,table_formatter,input_reader}.{h,cpp}` | Week 4 |
| **M6** | Advanced features | `src/features/{trip_planner,fares,statistics}.{h,cpp}`, `tests/test_features.cpp` | Week 5 |
| **M7** | Integration, CI, report | `main.cpp`, `src/core/transit_system.{h,cpp}`, `CMakeLists.txt`, `tests/test_integration.cpp`, `Report.md` | Week 6 |

### 12.2 Interface freeze protocol

1. **Week 1, day 3:** all public headers are written by their owners and committed to
   `include/transit/`. Bodies may be stubs that `throw std::logic_error("TODO")`.
2. From that moment, changing a public signature requires a PR labelled `interface-change`,
   approval from M7 **and** every member who calls it.
3. Stub-first means M5 can build the entire menu against real headers before any logic
   exists, and M3 can compile against M1/M2 stubs.

### 12.3 Dependency graph (who blocks whom)

```mermaid
flowchart LR
    M2[M2 Entities] --> M1[M1 Structures]
    M1 --> M3[M3 Managers]
    M2 --> M3
    M1 --> M4[M4 Sorting]
    M2 --> M4
    M3 --> M5[M5 UI]
    M2 --> M6[M6 Features]
    M1 --> M6
    M3 --> M7[M7 Integration]
    M4 --> M7
    M5 --> M7
    M6 --> M7
```

Critical path: **M2 → M1 → M3 → M7**. M2 and M1 must not slip; everyone else has stub
headers to work against.

### 12.4 Git workflow

- `main` is always green (CI runs build + tests on every push).
- One branch per member: `feat/m1-structures`, `feat/m5-ui`, …
- Squash-merge PRs; PR template asks for "what changed, what is tested, what is stubbed".
- Commit messages: `m1: implement AVL delete with two children`.
- No direct pushes to `main`; M7 is the only reviewer required, but cross-review is encouraged.

### 12.5 Weekly sync agenda (30 min)

1. Demo of the week's deliverable (5 min each, 35 min total → keep to 3 min).
2. Interface changes proposed.
3. Blockers and reassignment.
4. Update `Report.md` "Progress" section.

---

## 13. Implementation Timeline

| Week | Milestone | Exit criteria |
|------|-----------|---------------|
| 1 | Design sign-off, repo + CMake + CI, **headers frozen** | `cmake --build` succeeds with stubs; CI green |
| 2 | M1 structures + M2 entities complete with unit tests | T-01…T-13 pass |
| 3 | M4 sorting/search + M3 managers in progress | T-20 passes; route CRUD works headless |
| 4 | M3 managers + M5 UI complete | Menu navigable; FR-01…FR-08 demonstrable |
| 5 | M6 trip planner, fares, statistics | T-14…T-19, A-01…A-04 pass |
| 6 | M7 integration, persistence hardening, report | All tests pass; `Report.md` ≥ 1000 words; demo rehearsed |
| 7 (buffer) | Polish, code review, viva preparation | Warning-free build, ASan clean, slides ready |

**Definition of done for any task:** code + unit test + doc comment + passes CI + reviewed.

---

## 14. Coding Standards & Build

### 14.1 Style

- Google C++ style, 4-space indent, 100-column limit, `snake_case` files, `PascalCase`
  types, `camelCase` methods, `trailing_` for members **or** `member_` — pick one
  (this document uses `member_`); be consistent per file.
- Headers use `#pragma once`; include what you use; forward-declare where possible.
- No raw `new`/`delete` outside the data-structure classes; use values, `std::vector`,
  `std::unique_ptr`.
- Every `.cpp` starts with a comment block: owner, purpose, date.

### 14.2 `CMakeLists.txt` skeleton

```cmake
cmake_minimum_required(VERSION 3.16)
project(UrbanTransitSystem CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if (MSVC)
  add_compile_options(/W4 /WX)
else()
  add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

add_library(transit_core
  src/data_structures/route_list.cpp
  src/data_structures/stop_tree.cpp
  src/data_structures/ticket_queue.cpp
  src/data_structures/stop_graph.cpp
  src/entities/stop.cpp
  src/entities/route.cpp
  src/entities/ticket.cpp
  src/entities/passenger.cpp
  src/entities/fare_table.cpp
  src/managers/route_manager.cpp
  src/managers/stop_manager.cpp
  src/managers/ticket_manager.cpp
  src/managers/passenger_manager.cpp
  src/sorting/multi_criteria_sorter.cpp
  src/sorting/route_filter.cpp
  src/features/trip_planner.cpp
  src/features/statistics.cpp
  src/ui/console_menu.cpp
  src/ui/table_formatter.cpp
  src/ui/input_reader.cpp
  src/core/transit_system.cpp)
target_include_directories(transit_core PUBLIC include)

add_executable(transit main.cpp)
target_link_libraries(transit PRIVATE transit_core)

enable_testing()
foreach(t structures entities managers sorting features integration)
  add_executable(test_${t} tests/test_${t}.cpp)
  target_link_libraries(test_${t} PRIVATE transit_core)
  add_test(NAME ${t} COMMAND test_${t})
endforeach()
```

### 14.3 CI (GitHub Actions, `.github/workflows/ci.yml`)

```yaml
name: ci
on: [push, pull_request]
jobs:
  build:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v4
      - run: sudo apt-get install -y cmake g++
      - run: cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
      - run: cmake --build build -j
      - run: ctest --test-dir build --output-on-failure
```

Add a second job with `-fsanitize=address,undefined` for the structures and managers tests.

---

## 15. Risks & Mitigations

| # | Risk | Likelihood | Impact | Mitigation |
|---|------|-----------|--------|------------|
| R1 | Interface churn after freeze | Medium | High | PR label + approval rule; stubs first |
| R2 | AVL delete bugs (two-child case) | High | Medium | Property test `validate()` after every op; reference implementation reviewed by M7 |
| R3 | Member unavailable | Medium | High | Every module has a named backup; headers + tests make takeover cheap |
| R4 | Scope creep (real-time data, GUI) | High | Medium | Scope list in §1.3 is contractual; new ideas go to `BACKLOG.md` |
| R5 | Memory leaks in list/tree | Medium | Medium | ASan job in CI from week 2 |
| R6 | Time zone / DST bugs in ticket validity | Low | Medium | Store `time_t`; compute validity in seconds, never in wall-clock arithmetic |
| R7 | CSV import of real data is messy | Medium | Low | Tolerant parser with per-line errors; sample generator |
| R8 | Forbidden STL used by accident | Medium | High | Code review checklist item; grep in CI for `std::list`, `std::map`, `std::priority_queue` under `src/data_structures/` |
| R9 | Floating-point money errors | Low | High | Integer cents everywhere; single formatting function |

---

## 16. Report Outline

Target: **≥ 1000 words**, 8–12 pages with diagrams. Suggested allocation:

| Section | Words | Content |
|---------|-------|---------|
| 1. Introduction & problem | 120 | City context, why manual process fails |
| 2. Requirements | 120 | Table of FR/NFR, scope |
| 3. System design | 180 | Layer diagram, class diagram, why layered |
| 4. Data structures | 250 | The three structures, diagrams, complexity table, **why each was chosen** |
| 5. Algorithms | 180 | Fare, sorting, Dijkstra, validation |
| 6. Implementation | 120 | Build, files, notable problems solved |
| 7. Testing | 100 | Strategy, table of key tests, coverage |
| 8. Teamwork | 80 | Division, git workflow, what went wrong and how it was fixed |
| 9. Conclusion & future work | 80 | Results, limitations, next steps |

### Draft text for Section 4 (data structures) — ready to reuse

> The system required three hand-written data structures, each chosen to match the access
> pattern of its module rather than for convenience. Routes are edited constantly while a
> timetable is being prepared, and staff mostly walk the timetable in order, so a doubly
> linked list (`RouteList`) was the natural container: insertion and removal at a known
> position are constant time, there is no reallocation, and backward traversal supports the
> "previous route" action in the console. The cost is linear search by identifier, which is
> acceptable because the list holds at most a few hundred routes and every search is a
> single cache-friendly pass.
>
> Stops, by contrast, are looked up by identifier on almost every operation: validating a
> ticket, planning a trip, resolving a route's stop list. They are also imported from CSV in
> ascending identifier order, which is precisely the worst case for an unbalanced binary
> search tree, degrading it to a linked list with O(n) search. We therefore implemented an
> AVL tree (`StopTree`) with height balancing. After every insertion and deletion the tree
> checks the balance factor of each node on the path back to the root and applies one of the
> four standard rotations when the factor leaves the range [−1, 1]. The height is bounded by
> 1.44·log₂(n), so 5 000 stops are at most 14 levels deep, and lookup, insertion and deletion
> are all O(log n). The ordered nature of the tree also gives range queries for free: listing
> all stops with identifiers between 200 and 400 is O(log n + k) rather than a full scan.
>
> Ticket requests are not served in arrival order. Accessible passengers, pre-booked groups
> and walk-in customers form distinct classes, and the counter must always serve the most
> urgent request while guaranteeing that a low-priority request is never starved. A binary
> min-heap (`TicketQueue`) satisfies both needs. Each request carries an integer priority
> composed of its class weight plus an ageing term equal to the minutes waited, and a
> monotonically increasing sequence number that breaks ties in favour of earlier arrival, so
> the queue is stable. Push and pop are O(log n); peeking at the next request is O(1); and
> rebuilding the heap from a saved file uses Floyd's method in O(n) rather than n insertions.
> The heap is stored in a `std::vector` used only as raw storage, with all heap logic written
> by hand, and a debug-only `isHeap()` check runs after every operation in the test suite.
>
> A fourth, auxiliary structure — an adjacency list (`StopGraph`) — is rebuilt from the route
> list whenever the network changes. It is not one of the three required structures but it
> makes trip planning a textbook shortest-path problem instead of a special case, and it
> keeps the graph construction in one place.

---

## 17. Appendix A — Sample Dataset

`data/` ships with a small but non-trivial network that exercises zones, transfers and
all four ticket types.

**Stops (8):** Central Station (A), Museum Island (A), River Park (B), Old Town (A),
University (B), Harbour (C), Airport (C), Stadium (B).

**Routes (4):**

| ID | Name | Mode | Stops | Minutes | Fare |
|----|------|------|-------|---------|------|
| 1 | Metro Line 1 | METRO | Central → Museum → River Park | 4 + 6 | 250 |
| 2 | Riverside Tram | TRAM | Harbour → River Park → Old Town | 9 + 7 | 200 |
| 3 | University Bus | BUS | Old Town → University → Stadium | 8 + 5 | 180 |
| 4 | Airport Express | BUS | Central → Harbour → Airport | 12 + 15 | 450 |

This yields a transfer path Central → Harbour (route 4) → River Park (route 2) and a
two-transfer path Central → Old Town → University → Stadium, which lets the trip planner
demonstrate the difference between "fastest" and "fewest stops".

**Passengers (3):** adult, student, senior — covers 0 %, 25 % and 50 % discounts.

---

## 18. Appendix B — Glossary

| Term | Meaning |
|------|---------|
| **Route** | An ordered list of stops served by one vehicle line |
| **Segment** | The link between two consecutive stops on a route |
| **Zone** | Fare ring (A innermost … C outermost); crossing zones costs more |
| **Zone span** | Number of distinct zones a journey touches |
| **Departure** | A scheduled start time of a route, in minutes after midnight |
| **Leg** | One continuous ride on a single route within a planned journey |
| **Transfer** | Changing from one route to another during a journey |
| **Load factor** | Booked seats ÷ capacity for a departure |
| **Ageing** | Increasing a queued request's effective priority as it waits, to prevent starvation |
| **Invariant** | A property that must hold before and after every public operation |

---

*End of design document. Change history: v1.0 — initial baseline, headers frozen at the
end of week 1.*
