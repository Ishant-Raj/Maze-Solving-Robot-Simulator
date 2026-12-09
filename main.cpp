#include <iostream>
#include <limits>
#include <string>
#include <vector>

#include "Maze.h"
#include "Robot.h"
#include "Solver.h"
#include "Utility.h"

int main() {
    Maze maze;
    Robot robot;
    Solver solver;
    Solver::Stats stats;
    std::vector<std::pair<int, int>> solution;
    bool hasMaze = false;

    Utility::printHeader();

    while (true) {
        Utility::printMenu();
        int choice = 0;
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
            case 1: {
                std::string path = "mazes/maze1.txt";
                if (maze.loadFromFile(path)) {
                    hasMaze = true;
                    solution.clear();
                    stats = Solver::Stats{};
                }
                break;
            }
            case 2: {
                std::string path = "mazes/maze2.txt";
                if (maze.loadFromFile(path)) {
                    hasMaze = true;
                    solution.clear();
                    stats = Solver::Stats{};
                }
                break;
            }
            case 3: {
                if (maze.loadCustomMaze()) {
                    hasMaze = true;
                    solution.clear();
                    stats = Solver::Stats{};
                }
                break;
            }
            case 4: {
                if (!hasMaze) {
                    std::cout << "Please load a maze first.\n";
                    break;
                }
                solution.clear();
                bool solved = solver.solve(maze, robot, solution, stats);
                (void)solved;
                Utility::printStats(stats);
                break;
            }
            case 5: {
                if (!hasMaze) {
                    std::cout << "Please load a maze first.\n";
                } else {
                    maze.display();
                }
                break;
            }
            case 6: {
                if (!hasMaze) {
                    std::cout << "No maze loaded to reset.\n";
                } else {
                    maze.reset();
                    solution.clear();
                    stats = Solver::Stats{};
                    std::cout << "Maze reset.\n";
                }
                break;
            }
            case 7: {
                std::cout << "Exiting program.\n";
                return 0;
            }
            default:
                std::cout << "Invalid choice.\n";
                break;
        }
    }

    return 0;
}
