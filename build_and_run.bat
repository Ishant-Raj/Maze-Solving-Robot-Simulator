cd@echo off
cd /d "%~dp0"
g++ -std=c++17 -Wall -Wextra -O2 main.cpp Maze.cpp Robot.cpp Solver.cpp Utility.cpp -o maze_robot.exe
maze_robot.exe
