# Maze-Solving Robot Simulator

## Project Abstract
This project implements a console-based maze-solving robot simulator in C++. It uses object-oriented programming, 2D arrays, recursion, and backtracking to navigate a maze from a start position to an exit while displaying the solution path and statistics.

## Features
- Multiple predefined maze layouts
- Custom maze input
- Recursive backtracking solver
- Step-by-step robot movement visualization
- Statistics such as recursive calls, visited cells, backtracks, path length, and execution time
- Browser demo with animated robot movement and random maze generation

## Project Summary
| Project Name | Technology Used | Source of Project | Brief Description | Project Outcomes |
|---|---|---|---|---|
| Maze-Solving Robot Simulator | C++, Backtracking, Recursion, 2D Arrays | SIH - Robotics & Drones theme | Simulates an autonomous robot navigating a grid maze from start to goal while avoiding obstacles, mirroring real robotics pathfinding logic. | 1. Implements backtracking algorithm for pathfinding<br>2. Visualizes explored vs. successful paths for analysis<br>3. Provides a functional extension to real robot navigation systems |

## How to Build
Use the following command:

```bash
g++ -std=c++17 -Wall -Wextra -O2 main.cpp Maze.cpp Robot.cpp Solver.cpp Utility.cpp -o maze_robot
```

## How to Run
```bash
./maze_robot
```

## File Structure
- main.cpp
- Maze.h / Maze.cpp
- Robot.h / Robot.cpp
- Solver.h / Solver.cpp
- Utility.h / Utility.cpp
- mazes/maze1.txt
- mazes/maze2.txt

## Sample Menu
1. Load Maze 1
2. Load Maze 2
3. Enter Custom Maze
4. Solve Maze
5. Display Maze
6. Reset
7. Exit
