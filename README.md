# 🍽️ Restaurant Management System
 
> A discrete-time simulation of a full restaurant operation — handling dine-in, takeaway, and delivery orders with dynamic resource allocation, priority scheduling, and real-time monitoring.
 
**Course:** Data Structures & Algorithms — CMP G104, Spring 2026  
**Language:** C++  
**Team:** Ereny Emad · Jody Ahmed · Karen Adel
 
---
 
## Table of Contents
 
- [Overview](#overview)
- [Features](#features)
- [Data Structures Used](#data-structures-used)
- [Order Lifecycle](#order-lifecycle)
- [Project Structure](#project-structure)
- [How to Build & Run](#how-to-build--run)
- [Input File Format](#input-file-format)
- [Output File Format](#output-file-format)
- [Simulation Modes](#simulation-modes)
- [Bonus Features](#bonus-features)
- [Team](#team)
---
 
## Overview
 
This project simulates a restaurant's order management system using incremental time steps. At each timestep, the simulation processes new orders, assigns them to available chefs, and then serves them via tables (dine-in), customer pickup (takeaway), or scooters (delivery).
 
The core challenge is applying the right data structures to handle priority-based scheduling, resource contention, and dynamic state changes — all in real time.
 
---
 
## Features
 
### Order Types
| Type | Code | Description |
|------|------|-------------|
| Dine-in Grilled | ODG | Requires a special chef (CS), served at a table |
| Dine-in Normal | ODN | Served at a table |
| Takeaway | OT | Prepared and picked up by customer |
| Delivery Cold | OVC | Cold delivery, cancellable |
| Delivery Grilled | OVG | Requires special chef, priority by price/size/distance |
| Delivery Normal | OVN | Standard delivery |
 
### Resource Management
- **Chefs**: Special (CS) and Normal (CN) chefs with configurable speeds
- **Tables**: Multiple capacities, supports table sharing with best-fit allocation
- **Scooters**: Configurable speed, scheduled maintenance after N orders
### Assignment Logic
- **Stage 1 (Chef Assignment)**: Priority order — OD → OT → OV, with FCFS for most types and weighted priority for OVG
- **Stage 2 (Serving)**: Best-fit for tables (with sharing), FCFS for scooters (OVC first, then shortest-distance scooter assigned first)
### Additional Services
- **OVC Cancellation**: Cancel a cold delivery order at any state (pending, cooking, or ready)
- **Overwait Detection**: OVG orders waiting too long get elevated to a high-priority list
- **Rescue Scooter**: A backup scooter takes over if a delivery scooter breaks down mid-route
- **Combo Orders**: Large orders prepared by up to 4 chefs (at least one CS) and delivered by 2+ scooters — highest priority of all
---
 
## Data Structures Used
 
| Component | Structure | Justification |
|-----------|-----------|---------------|
| Pending OD / OT / OVN / OVC orders | `LinkedQueue` (FCFS Queue) | Orders served in arrival order |
| Pending OVG orders | `priQueue` (Priority Queue) | Weighted priority by price, size, distance |
| Cooking orders | `Cook_Ords` structure | Tracks chef–order pairs during preparation |
| Ready OV orders | `RDY_OV` structure | Separates ready delivery orders for scooter assignment |
| OVC pending orders | `Pend_OVC` structure | Enables O(1) cancellation lookup |
| Table fitting | `Fit_Tables` structure | Best-fit bin-packing for seat allocation |
| Overwait OVG orders | `priQueue` | Sorted by `currentTime - TQ` descending |
| Scooter / Chef tracking | Array-based structures | Fast index access for utilization tracking |
| General stack utility | `ArrayStack` / `StackADT` | Used internally where LIFO order is needed |
 
---
 
## Order Lifecycle
 
```
 TQ            TA              TR              TS              TF
  │             │               │               │               │
  ▼             ▼               ▼               ▼               ▼
[PENDING] ──► [COOKING] ──► [READY] ──► [IN-SERVICE] ──► [FINISHED]
 Waiting        Chef           Done           On table /        Served /
 for chef      preparing      by chef        in delivery       Delivered
 
Timeline Metrics:
  Idle Time 1   = TA - TQ       (waiting for chef)
  Cook Period   = TR - TA       (being prepared)
  Idle Time 2   = TS - TR       (waiting for service)
  Service Dur.  = TF - TS       (eating / delivery trip)
  Total Wait    = Idle1 + Cook  = Tw
```
 
---
 
## Project Structure
 
```
📦 RestaurantManagement/
│
├── 📂 derived_ds/              # Custom data structure implementations
│   ├── ArrayStack.h
│   ├── Cook_Ords.h
│   ├── Fit_Tables.h
│   ├── LinkedQueue.h
│   ├── Node.h
│   ├── Pend_OVC.h
│   ├── QueueADT.h
│   ├── RDY_OV.h
│   ├── StackADT.h
│   ├── priNode.h
│   └── priQueue.h
│
├── 📂 output/                  # Generated output files
│
├── Action.h                    # Base action class
├── CancelAction.cpp            # Handles OVC cancellation actions
├── RequestAction.cpp           # Handles new order request actions
├── Chefs.cpp / Chefs.h         # Chef entity and logic
├── Orders.h                    # Order entity definitions
├── ComboOrders.h               # Combo order logic (bonus)
├── Defs.h                      # Global constants and enums
├── Restaurant.cpp / .h         # Core simulation engine
├── Tables.cpp / Tables.h       # Table management
├── Scooters.cpp                # Scooter management
├── UI.cpp / UI.h               # Interactive mode display
├── main.cpp                    # Entry point
│
├── input1.txt – input6.txt     # Sample input test files
│
└── Restaurant.sln              # Visual Studio solution file
```
 
---
 
## How to Build & Run
 
### Prerequisites
- **Windows**: Visual Studio 2019+ (open `Restaurant.sln`)
- **Linux / macOS**: g++ with C++17 support
### Compile (Linux/macOS)
```bash
g++ -std=c++17 -o restaurant main.cpp Restaurant.cpp Chefs.cpp Scooters.cpp Tables.cpp UI.cpp CancelAction.cpp RequestAction.cpp
```
 
### Run
```bash
./restaurant
```
 
Or on Windows, build and run via Visual Studio.
 
### On Launch
```
Select mode:
  1 - Interactive Mode
  2 - Silent Mode
```
 
---
 
## Input File Format
 
```
25 13               → CN_count  CS_count
3 2                 → CN_speed  CS_speed  (dishes/timestep)
20 150              → S_count   S_speed   (scooters & meters/timestep)
8 23                → Main_Ords Main_Dur  (maintenance config)
20                  → Total number of tables
5 3  2 4  7 5  6 8  → pairs of (count, capacity) for each table group
800                 → TH overwait threshold
800                 → Total number of actions (M)
 
Then M action lines:
 
Q ODG 7 1 15 110 4 14 Y    → Request: type, TQ, ID, size, price, seats, duration, canShare
Q OVC 9 2 7 56 2150        → Request: type, TQ, ID, size, price, distance
Q ODN 9 3 21 300 8 30 N
X 15 2                     → Cancel: Tcancel, order ID (OVC only)
```
 
---
 
## Output File Format
 
Each finished order is printed as:
```
TF  ID  TQ  TA  TR  TS  Ti  TC  Tw  Tserv
```
Lines are sorted by `TF` in **descending order**.
 
### End-of-file Statistics
1. Total orders by type
2. Total chefs by type
3. Total scooters
4. % finished vs % cancelled orders
5. % overwait orders
6. Averages: Ti, TC, Tw, Tserv
7. Scooter utilization %
8. Chef utilization %
---
 
## Simulation Modes
 
### Interactive Mode
Displays the full system state at every timestep:
- Pending orders per list
- Available chefs and their IDs
- Cooking orders with chef assignments
- Ready orders per list
- Available tables with free seats
- Available scooters
- In-service orders with table/scooter ID
- Scooters in maintenance or returning
- Cancelled and finished order IDs
Press any key to advance to the next timestep.
 
### Silent Mode
Runs the full simulation without screen output and writes results directly to the output file.
 
```
Simulation Starts in Silent mode ...
Simulation ends, Output file created
```
 
---
 
## Bonus Features
 
All bonus features are fully implemented:
 
| Feature | Weight | Description |
|---------|--------|-------------|
| **OVG Overwait** | 3% | Ready OVG orders waiting beyond threshold `TH` are moved to a high-priority overwait list, sorted by `currentTime - TQ` descending |
| **Rescue Scooter** | 3% | If a scooter breaks down mid-delivery, a rescue scooter is dispatched; the failed scooter returns to base and enters maintenance |
| **Combo Orders** | 4% | Orders requiring up to 4 chefs (≥1 CS) and 2+ scooters; always given highest assignment priority in both stages |
 
---
 
## Team
 
| Name | 
|------|
| Ereny Emad |
| Jody Ahmed |
| Karen Adel |
 
---
 
*CMP G104 — Spring 2026*
