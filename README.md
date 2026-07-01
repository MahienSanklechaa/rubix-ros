# Rubik's Cube Solver & Visualizer

A high-performance Rubik's Cube solver implemented in C++ featuring advanced heuristic search algorithms and real-time visualization via ROS 2.

## Features
* **Algorithms:** Implemented BFS, DFS, IDDFS, and Korf’s IDA* with custom Pattern Databases for optimal pruning.
* **Performance:** Optimized C++ backend achieving sub-second solve times for optimized states and ~10s for 14-move depth.
* **ROS 2 Integration:** Synchronized 3D rendering of heuristic-based solve sequences.
* **Modularity:** Clean OOP architecture utilizing inheritance, virtual functions, and operator overloading.

## Performance Metrics

| Algorithm | Avg Solve Time (8-move) | Best Use Case |
| :--- | :--- | :--- |
| **IDDFS** | < 3s (Average) | Benchmarking / Small depth |
| **IDA*** | < 10.2s (14-move) | Complex state solving |

## Project Structure
* `src/Model/`: Bitboard representations and cube state management.
* `src/Solver/`: Implementation of blind and heuristic-based solvers.
* `src/PatternDatabases/`: Precomputed heuristic databases for IDA*.
* `ros2_ws/`: Visualization queue and rendering nodes.

## Getting Started

### Prerequisites
* GCC or Clang (C++17 or higher)
* ROS 2 (for visualization components)

### Compilation
Compile the standalone solver using the following command:
```bash
g++ -O3 main.cpp src/Model/*.cpp src/Solver/*.cpp -I src -o standalone_solver
