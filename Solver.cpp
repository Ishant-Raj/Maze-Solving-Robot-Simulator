#include "Solver.h"

#include <chrono>
#include <iostream>
#include <vector>

bool Solver::solve(Maze& maze, Robot& robot, std::vector<std::pair<int, int>>& solution, Stats& stats) {
    auto start = std::chrono::high_resolution_clock::now();

    std::pair<int, int> startPos = maze.startPosition();
    std::pair<int, int> exitPos = maze.exitPosition();

    if (startPos.first < 0 || exitPos.first < 0) {
        std::cout << "Maze must contain both S and E.\n";
        return false;
    }

    std::vector<std::vector<char>> grid = maze.grid();
    std::vector<std::vector<bool>> visited(grid.size(), std::vector<bool>(grid[0].size(), false));
    std::vector<std::pair<int, int>> path;

    bool found = backtrack(startPos.first,
                           startPos.second,
                           exitPos,
                           grid,
                           visited,
                           path,
                           solution,
                           stats);

    auto end = std::chrono::high_resolution_clock::now();
    stats.executionTimeMs = std::chrono::duration<double, std::milli>(end - start).count();
    stats.pathLength = static_cast<int>(solution.size());
    stats.solved = found;

    if (found) {
        maze.setGrid(grid);
        robot.animateSolution(solution);
        std::cout << "\nSolved Maze\n";
        for (const auto& row : grid) {
            for (char ch : row) {
                std::cout << ch << ' ';
            }
            std::cout << '\n';
        }
        std::cout << "\nPath Coordinates\n";
        for (const auto& coordinate : solution) {
            std::cout << '(' << coordinate.first << ',' << coordinate.second << ")\n";
        }
    } else {
        std::cout << "No path found.\n";
    }

    return found;
}

bool Solver::backtrack(int row,
                       int col,
                       const std::pair<int, int>& exit,
                       std::vector<std::vector<char>>& grid,
                       std::vector<std::vector<bool>>& visited,
                       std::vector<std::pair<int, int>>& path,
                       std::vector<std::pair<int, int>>& solution,
                       Stats& stats) {
    ++stats.recursiveCalls;
    visited[row][col] = true;
    ++stats.visitedCells;
    path.emplace_back(row, col);

    if (row == exit.first && col == exit.second) {
        solution = path;
        return true;
    }

    const std::vector<std::pair<int, int>> directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    for (const auto& direction : directions) {
        int nextRow = row + direction.first;
        int nextCol = col + direction.second;
        if (!isValidMove(nextRow, nextCol, grid, visited)) {
            continue;
        }

        grid[nextRow][nextCol] = '*';
        bool found = backtrack(nextRow, nextCol, exit, grid, visited, path, solution, stats);
        if (found) {
            return true;
        }
        ++stats.backtracks;
        grid[nextRow][nextCol] = '.';
        visited[nextRow][nextCol] = false;
        path.pop_back();
    }

    return false;
}

bool Solver::isValidMove(int row,
                         int col,
                         const std::vector<std::vector<char>>& grid,
                         const std::vector<std::vector<bool>>& visited) const {
    if (row < 0 || row >= static_cast<int>(grid.size()) || col < 0 || col >= static_cast<int>(grid[0].size())) {
        return false;
    }
    if (grid[row][col] == '#') {
        return false;
    }
    if (visited[row][col]) {
        return false;
    }
    return true;
}
