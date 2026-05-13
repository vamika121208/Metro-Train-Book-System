Metro Train Booking System

A console-based metro rail booking system written in **C++17**, built around a real graph model of a multi-line metro network. Demonstrates practical application of core data structures — Graph, Dijkstra + Min-Heap, Stack, Queue, Hash Map, Vector — in a working terminal application.

---

## Features

- **Multi-line metro network** — 11 stations across Red, Blue, and Green lines with interchange support
- **Shortest route finder** — Dijkstra's algorithm finds the minimum-stop path between any two stations
- **Ticket booking** — auto-generated PNR, seat assignment, fare calculation
- **PNR lookup** — retrieve full booking details and route by PNR
- **Booking history** — tabular view of all bookings with seat availability
- **Network validation** — BFS connectivity check runs at startup before the menu appears
- **Coloured terminal UI** — ANSI-coded output with per-line colours and interchange markers

---

## Network Map

```
[RED]    Airport ─── Central Park* ─── City Hall* ─── Old Market ─── Stadium

[BLUE]   University ─── City Hall* ─── Tech Hub* ─── Mall ─── Riverside*

[GREEN]  Central Park* ─── Tech Hub* ─── Museum ─── Harbor ─── Riverside*

         * = Interchange station
```

**11 stations · 14 edges · 3 lines · 4 interchange nodes**

---

## Build & Run

**Requirements:** g++ with C++17 support (GCC 7+ / Clang 5+ / MSVC 2017+)

```bash
# Compile
g++ -std=c++17 -o metro metro_booking.cpp

# Run
./metro
```

On Windows:
```cmd
g++ -std=c++17 -o metro.exe metro_booking.cpp
metro.exe
```

> **Note:** ANSI colour codes require a colour-capable terminal. On Windows, use Windows Terminal or enable virtual terminal processing. PowerShell and CMD may show raw escape codes.

---

## Usage

```
MAIN MENU

  [1]  Book a Ticket
  [2]  View Metro Map
  [3]  Find Shortest Route
  [4]  View My Booking (PNR)
  [5]  View All Bookings
  [6]  Exit
```

### Booking a Ticket
1. Select **[1]** from the menu
2. Choose your **FROM** station (numbered list)
3. Choose your **TO** station
4. Dijkstra runs instantly — the route and fare are displayed
5. Enter passenger name and journey date
6. Confirm → ticket printed with PNR and seat number

### Fare Formula
```
Fare (₹) = 10 + (number_of_stops × 5)
```

### Example Route
Airport → Museum via interchange at Central Park and Tech Hub:
```
● Airport
│
● Central Park  [interchange]
│
● Tech Hub      [interchange]
│
● Museum

Stops: 3    Fare: ₹25
```

---

## Data Structures

| Structure | C++ Type | Role | Complexity |
|---|---|---|---|
| **Graph (Adj. List)** | `vector<vector<Edge>>` | Metro network topology | O(V+E) space |
| **Min-Heap** | `priority_queue<pair<int,int>, ..., greater<>>` | Dijkstra shortest path | O((V+E) log V) |
| **Stack** | `stack<int>` | Path reconstruction from `prev[]` | O(path length) |
| **Queue** | `queue<int>` | BFS network connectivity check | O(V+E) |
| **Hash Map** | `unordered_map<string, int>` | Station name → graph index | O(1) avg |
| **Vector** | `vector<Booking>`, `vector<Seat>` | Dynamic booking & seat records | O(1) append |
| **Struct** | `Booking`, `Seat`, `Station`, `Edge` | Typed data grouping | O(1) field access |

### Why each choice was made

**Adjacency List over Matrix** — With 11 stations and 14 edges, the graph is sparse. A matrix wastes O(V²) = 121 cells for 14 actual connections. The list uses O(V+E) space and traversal is proportional to actual degree.

**Dijkstra over BFS / Bellman-Ford** — All edge weights are ≥ 0 (stop counts), making Dijkstra optimal. BFS only works for unweighted graphs. Bellman-Ford is O(VE) with no benefit here.

**Explicit Stack over Recursion** — Both reverse the `prev[]` path. An explicit stack avoids call-stack overflow on long routes and makes the reversal intent explicit.

**Vector over Linked List** — Cache-friendly, O(1) random access, amortised O(1) push. No scenario in this system where a linked list wins.

**`struct` over `class` for records** — `Booking` and `Seat` are plain data holders with no invariants to enforce. Using `struct` communicates that clearly.

---

## Code Structure

```
metro_booking.cpp
│
├── Structs          Edge, Station, Booking, Seat
│
├── class MetroGraph
│   ├── addStation(), addEdge()          — build the graph
│   ├── dijkstra(src)                    — returns dist[] and prev[]
│   ├── getPath(prev, dst)               — Stack-based reconstruction
│   ├── isConnected()                    — BFS from node 0
│   └── fare(stops)                      — ₹10 + stops×5
│
├── class SeatManager
│   ├── bookSeat(name)                   — first free seat
│   ├── availableSeats()
│   └── releaseByPnr(name)
│
├── class BookingManager
│   ├── addBooking(...)                  — push to vector, return PNR
│   ├── findByPNR(pnr)                   — linear scan
│   └── all()                           — const ref to booking vector
│
└── main()
    ├── buildNetwork()                   — wires all stations and edges
    └── Menu loop (options 1–6)
```

---

## Extending the System

Some natural next steps:

- **Cancel booking** — `SeatManager::releaseByPnr()` is already implemented; add a menu option that also marks the booking cancelled
- **Multiple passengers per booking** — extend `Booking` struct with a `vector<string>` for names
- **Text-based station input** — the `nameToIdx` hash map is already built; just read a string and look it up
- **Timed trains** — add departure times to `Train` structs and filter by time of day
- **Persistent storage** — serialize `vector<Booking>` to a CSV or binary file on exit, reload on startup

---


## License

MIT — free to use, modify, and distribute.
