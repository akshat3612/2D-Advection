# Project 1, Milestone 1: Serial Advection

## Overview

This project implements a 2D advection equation solver using the the Lax method.

## Files

| File | Description |
|------|-------------|
| `advection.c` | Main solver implementation |
| `timer.c` | Timer utility functions |
| `timer.h` | Timer header file |
| `snapshot.py` | Generates snapshot images at t=0, T/2, T |
| `animate.py` | Creates GIF animation of simulation |
| `Makefile` | Build automation |

## Building

```bash
make
```

## Running

```bash
./advection N L T u v
```

**Parameters:**
- `N` - Grid size (NxN)
- `L` - Domain length (meters)
- `T` - Total simulation time (seconds)
- `u` - Velocity in x-direction (m/s)
- `v` - Velocity in y-direction (m/s)

**Example:**
```bash
./advection 800 1.0 1.0 1.0 1.0
```

## Run All Test Cases

```bash
make run-all
```

This runs all four required grid sizes: 800x800, 1600x1600, 3200x3200, 6400x6400.

## Visualization

Generate snapshots:
```bash
python snapshot.py
```

Generate animation:
```bash
python animate.py
```

## Clean

```bash
make clean
```
