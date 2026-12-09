#include "Utility.h"

#include <iostream>

#include "Solver.h"

void Utility::printHeader() {
    std::cout << "\n====== Maze Solving Robot ======\n";
}

void Utility::printMenu() {
    std::cout << "\n1. Load Maze 1\n";
    std::cout << "2. Load Maze 2\n";
    std::cout << "3. Enter Custom Maze\n";
    std::cout << "4. Solve Maze\n";
    std::cout << "5. Display Maze\n";
    std::cout << "6. Reset\n";
    std::cout << "7. Exit\n";
    std::cout << "Enter your choice: ";
}

void Utility::printStats(const Solver::Stats& stats) {
    std::cout << "\nStatistics\n";
    std::cout << "Recursive Calls : " << stats.recursiveCalls << "\n";
    std::cout << "Visited Cells   : " << stats.visitedCells << "\n";
    std::cout << "Backtracks      : " << stats.backtracks << "\n";
    std::cout << "Path Length     : " << stats.pathLength << "\n";
    std::cout << "Execution Time  : " << stats.executionTimeMs << " ms\n";
    std::cout << (stats.solved ? "Maze Solved Successfully.\n" : "Maze Not Solved.\n");
}

