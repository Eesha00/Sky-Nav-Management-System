# SkyNAV Management System

SkyNAV is a C++ console application for managing a flight network, searching routes, discovering connecting flights, and booking tickets. It uses core Data Structures & Algorithms (DSA) such as graphs (adjacency lists), linked lists, queues, and Dijkstra’s shortest path to compute the cheapest route.

## Features

- Load dataset from text files:
  - `Flights.txt` (flight routes)
  - `HotelCharges_perday.txt` (city/hotel per-day charges)
- Search direct flights for a given **origin → destination** and **date**
- Discover **connecting flights** (2-leg routes) with layover validation
- Book flights (interactive console)
- View the complete flight network (all routes)
- View hotel information for each city
- Find the **cheapest route** by total ticket price using **Dijkstra’s algorithm**
- Extras: flight trivia mini-game + currency converter

## Dataset / Project Stats (resume-ready)

- **Cities (airports) in dataset:** **11** (loaded from `HotelCharges_perday.txt`)
- **Flight connections (edges) in dataset:** **31** records (loaded from `Flights.txt`)
- **Graph representation:** adjacency list (`AdjList` + `Node` linked list)
- **Shortest path:** Yes — **Dijkstra (min-heap priority_queue)** for cheapest route by price
- **Algorithms implemented:**
  - Dijkstra’s shortest path (cheapest cost)
  - Connecting flight discovery (2-leg search with layover constraint)
  - Path reconstruction via parent array
- **Key data structures used:**
  - Graph (Adjacency List)
  - Linked List (`Node`)
  - Queue (custom `Queue` for flights)
  - Min-Heap (`priority_queue` with `greater<>`) in Dijkstra
  - Arrays / vectors (`vector`, dynamic arrays for city storage)
- **Code size:** 1 main C++ source file (`FlightManagement.cpp`) + 2 dataset files
- **Classes implemented:** 6 (`Flight`, `Node`, `AdjList`, `Hotel`, `Graph`, `Queue`)

## Project Structure

- `FlightManagement.cpp` — main program (graph building, search, booking, Dijkstra)
- `Flights.txt` — flights dataset
- `HotelCharges_perday.txt` — cities + hotel charge dataset

## How to Run

### Requirements

- Windows (uses `windows.h` for colored console output)
- A C++ compiler (MinGW g++, MSVC, or clang)

### Compile

```bash
g++ -std=c++17 -O2 FlightManagement.cpp -o FlightManagement
```

### Run

Make sure `Flights.txt` and `HotelCharges_perday.txt` are in the same folder as the executable:

```bash
./FlightManagement
```

## Notes

- `MAX_CITIES` is set to **11** in `main()` and should match the number of cities in `HotelCharges_perday.txt`.
- Flight data is loaded only when both origin and destination cities exist in the hotel/city dataset.

## Example Resume Bullet

- Built a C++ flight-network management system using a **graph adjacency list**, **custom queue**, and **Dijkstra’s algorithm** (min-heap) to compute **cheapest routes** across **11 cities** and **31 flight connections**, supporting direct + connecting-flight search and interactive booking.