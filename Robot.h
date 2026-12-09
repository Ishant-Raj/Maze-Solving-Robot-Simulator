#pragma once

#include <string>
#include <utility>
#include <vector>

class Robot {
public:
    Robot();

    void animateSolution(const std::vector<std::pair<int, int>>& solution);

private:
    std::pair<int, int> position_{-1, -1};
    std::vector<std::pair<int, int>> path_;
    int steps_{0};

    std::string directionName(const std::pair<int, int>& from, const std::pair<int, int>& to) const;
};
