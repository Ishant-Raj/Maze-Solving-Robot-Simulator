#pragma once

#include <utility>
#include <vector>

#include "Maze.h"
#include "Robot.h"

class Solver {
public:
    struct Stats {
        int recursiveCalls{0};
        int backtracks{0};
        int visitedCells{0};
        int pathLength{0};
        double executionTimeMs{0.0};
        bool solved{false};
    };

    bool solve(Maze& maze, Robot& robot, std::vector<std::pair<int, int>>& solution, Stats& stats);

private:
    bool backtrack(int row,
                   int col,
                   const std::pair<int, int>& exit,
                   std::vector<std::vector<char>>& grid,
                   std::vector<std::vector<bool>>& visited,
                   std::vector<std::pair<int, int>>& path,
                   std::vector<std::pair<int, int>>& solution,
                   Stats& stats);

    bool isValidMove(int row,
                     int col,
                     const std::vector<std::vector<char>>& grid,
                     const std::vector<std::vector<bool>>& visited) const;
};
