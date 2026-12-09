#pragma once

#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <utility>
#include <vector>

class Maze {
public:
    Maze();

    bool loadFromFile(const std::string& path);
    bool loadCustomMaze();
    void reset();
    void display() const;

    bool isInside(int row, int col) const;
    bool isWall(int row, int col) const;
    bool isFree(int row, int col) const;
    bool isStart(int row, int col) const;
    bool isExit(int row, int col) const;

    const std::vector<std::vector<char>>& grid() const;
    void setGrid(const std::vector<std::vector<char>>& grid);
    std::string toString() const;
    std::pair<int, int> startPosition() const;
    std::pair<int, int> exitPosition() const;
    int rows() const;
    int cols() const;

private:
    std::vector<std::vector<char>> mazeGrid_;
    std::vector<std::vector<char>> originalGrid_;
    std::pair<int, int> start_{-1, -1};
    std::pair<int, int> exit_{-1, -1};
    int rows_{0};
    int cols_{0};

    void findStartAndExit();
    std::string trim(const std::string& input) const;
};
