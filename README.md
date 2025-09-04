# Traffic Routier Simulation

This project simulates road traffic on a grid-based map, supporting both single-threaded and multi-threaded (concurrent) vehicle movement and traffic light management.

## Features

- Visual representation of roads, vehicles, and traffic lights.
- Random placement of vehicles on the map.
- Two modes:
  - **Single-threaded:** Simple vehicle movement.
  - **Multi-threaded:** Vehicles and traffic lights managed by threads.
- Map and simulation parameters loaded from a text file.

## File Structure

- `traffic.c` — Main simulation logic and entry point.
- `routier.c` — Additional simulation logic (concurrent features).
- `traffic.h` — Shared data structures and function declarations.
- `carte.txt` — Map configuration file.
- `README.md` — Project documentation.

## How to Run

1. **Compile the project:**

   ```sh
   gcc -o traffic.exe traffic.c routier.c -lpthread