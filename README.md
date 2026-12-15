# Smart Parking Management System in C

A command-line parking slot management application built in C using a singly linked list and dynamic memory allocation (`malloc` / `free`), developed during training at Vector India Pvt Ltd.

## Features
- Initializes 10 parking slots dynamically as a singly linked list (`date`, `time`, and `parking` structs).
- Handles vehicle entry and exit with 2-wheeler and 4-wheeler tracking.
- Validates duplicate vehicle numbers and entry/exit date and time bounds.
- Supports vehicle search by number and live slot/occupancy summaries.
- Frees allocated linked-list nodes from heap memory on exit.

## Build & Run
```bash
gcc 1a.c -o parking_system
./parking_system
```
