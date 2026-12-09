#include "Robot.h"

#include <iostream>

Robot::Robot() = default;

void Robot::animateSolution(const std::vector<std::pair<int, int>>& solution) {
    if (solution.empty()) {
        std::cout << "No path available.\n";
        return;
    }

    std::cout << "\nRobot Started...\n";
    path_.clear();
    position_ = solution.front();
    path_.push_back(position_);
    steps_ = 0;

    for (size_t index = 1; index < solution.size(); ++index) {
        const auto& from = solution[index - 1];
        const auto& to = solution[index];
        std::cout << "Moving " << directionName(from, to) << "...\n";
        position_ = to;
        path_.push_back(position_);
        ++steps_;
    }

    std::cout << "Destination Reached!\n";
}

std::string Robot::directionName(const std::pair<int, int>& from, const std::pair<int, int>& to) const {
    if (to.first < from.first) {
        return "Up";
    }
    if (to.first > from.first) {
        return "Down";
    }
    if (to.second < from.second) {
        return "Left";
    }
    return "Right";
}
