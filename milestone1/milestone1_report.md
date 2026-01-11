# Project 1, Milestone 1: Serial Advection

## Introduction

**Name:** Akshat Singhania

**CNET ID:** singhania

### System Configuration

| Component | Details |
|-----------|---------|
| Machine   | Apple MacBook Pro |
| CPU       | Apple M4 Pro (ARM64) |
| Compiler  | gcc-15 |
| Flags     | `-O3` |
| OS        | macOS |

### Simulation Parameters

| Parameter | Value |
|-----------|-------|
| Domain Length (L) | 1.0 m |
| Velocity u | 1.0 m/s |
| Velocity v | 1.0 m/s |
| Total Time (T) | 1.0 s |
| Initial Condition | Gaussian, sigma^2 = 1/200 |

---

## Numerical Method

The 2D advection equation is solved using the **Lax scheme**:

$$C_{i,j}^{n+1} = \frac{1}{4}(C_{i-1,j}^n + C_{i+1,j}^n + C_{i,j-1}^n + C_{i,j+1}^n) - \frac{\Delta t}{2\Delta x}[u(C_{i+1,j}^n - C_{i-1,j}^n) + v(C_{i,j+1}^n - C_{i,j-1}^n)]$$

---

## Verification

### 800 x 800
![800x800 Snapshots](Advection_Snapshot_800x800.png){width=80%}

### 1600 x 1600
![1600x1600 Snapshots](Advection_Snapshot_1600x1600.png){width=80%}

### 3200 x 3200
![3200x3200 Snapshots](Advection_Snapshot_3200x3200.png){width=80%}

### 6400 x 6400
![6400x6400 Snapshots](Advection_Snapshot_6400x6400.png){width=80%}

**Animation:** [advection3200x3200.gif](advection3200x3200.gif)

### Observations

- The Gaussian pulse advects diagonally (45°) as expected for u = v = 1.0 m/s
- Periodic boundary conditions correctly wrap the pulse across domain edges
- Numerical diffusion causes the pulse to spread over time (characteristic of Lax method)
- Higher resolution grids show sharper features due to reduced numerical diffusion per physical distance

---

## Performance

### Computed Parameters

| Grid Size | Δx | Δt | NT | Memory (MB) |
|:---------:|:------:|:--------:|:-----:|:-----------:|
| 800x800   | 1.25e-3 | 2.21e-4 | 4,519  | ~9.8 |
| 1600x1600 | 6.25e-4 | 1.11e-4 | 9,045  | ~39.1 |
| 3200x3200 | 3.13e-4 | 5.53e-5 | 18,096 | ~156.3 |
| 6400x6400 | 1.56e-4 | 2.76e-5 | 36,198 | ~625.0 |


### Timing Results

| Problem Size | Grind Rate (x10^6 cells/sec) | Time to Solution (s) |
|:------------:|:---------------------------:|:--------------------:|
| 800 x 800    | 1061.76                     | 2.72                 |
| 1600 x 1600  | 982.76                      | 23.56                |
| 3200 x 3200  | 1001.12                     | 185.10               |
| 6400 x 6400  | 1038.45                     | 1427.77              |

---
