#pragma once

#include "Solver.h"

class Utility {
public:
    static void printMenu();
    static void printHeader();
    static void printStats(const Solver::Stats& stats);
};
