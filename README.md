# Parking Lot Management System

A console-based Parking Lot Management System built in C++ as a DSA + OOP mini project.

## Features
- Multi-floor parking with separate car and bike spots
- Automatic slot allocation based on vehicle type
- Ticket generation with entry/exit gate tracking and timestamps
- Automatic bill calculation based on parking duration
- Parking history log
- Interactive console menu

## Design

### Classes (OOP)
- **Vehicle** — stores license plate, owner name, and vehicle type
- **ParkingSpot** — tracks occupancy status and the vehicle parked in it
- **ParkingFloor** — manages a collection of typed parking spots
- **ParkingLot** — manages multiple floors, handles parking/unparking logic
- **Ticket** — records entry/exit time and gate info for billing

### Data Structures (DSA)
- `vector` — stores floors, spots, and parking history
- `unordered_map` — provides O(1) average lookup for active tickets by license plate

## How to Run

```bash
g++ main.cpp -o main.exe
./main.exe
```

## Sample Flow
1. Enter number of floors and spots per type at startup
2. Use the menu to park a vehicle (enter plate, owner, type, entry gate)
3. Unpark a vehicle (enter plate, exit gate) — bill is calculated automatically
4. View live lot status or full parking history anytime