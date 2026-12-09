#include "Maze.h"

#include <sstream>

Maze::Maze() = default;

bool Maze::loadFromFile(const std::string& path) {
    std::ifstream input(path);
    if (!input.is_open()) {
        std::cout << "Unable to open maze file: " << path << "\n";
        return false;
    }

    std::vector<std::string> rawRows;
    std::string line;
    while (std::getline(input, line)) {
        std::string trimmed = trim(line);
        if (!trimmed.empty()) {
            rawRows.push_back(trimmed);
        }
    }

    if (rawRows.empty()) {
        std::cout << "The maze file is empty.\n";
        return false;
    }

    rows_ = static_cast<int>(rawRows.size());
    cols_ = static_cast<int>(rawRows[0].size());
    mazeGrid_.clear();
    mazeGrid_.resize(rows_, std::vector<char>(cols_, '.'));

    for (int r = 0; r < rows_; ++r) {
        if (static_cast<int>(rawRows[r].size()) != cols_) {
            std::cout << "Maze rows must be the same width.\n";
            return false;
        }
        for (int c = 0; c < cols_; ++c) {
            mazeGrid_[r][c] = rawRows[r][c];
        }
    }

    originalGrid_ = mazeGrid_;
    findStartAndExit();
    std::cout << "Loaded maze from file.\n";
    return true;
}

bool Maze::loadCustomMaze() {
    int rows = 0;
    int cols = 0;

    std::cout << "Enter the number of rows: ";
    std::cin >> rows;
    std::cout << "Enter the number of columns: ";
    std::cin >> cols;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (rows <= 0 || cols <= 0) {
        std::cout << "Rows and columns must be positive.\n";
        return false;
    }

    std::cout << "Enter each row using S, E, #, or . (no spaces):\n";
    mazeGrid_.clear();
    mazeGrid_.resize(rows, std::vector<char>(cols, '.'));

    for (int r = 0; r < rows; ++r) {
        std::string line;
        std::getline(std::cin, line);
        line = trim(line);
        if (static_cast<int>(line.size()) != cols) {
            std::cout << "Row length does not match the specified number of columns.\n";
            return false;
        }
        for (int c = 0; c < cols; ++c) {
            char ch = line[c];
            if (ch != 'S' && ch != 'E' && ch != '#' && ch != '.') {
                std::cout << "Invalid character detected. Use only S, E, #, or .\n";
                return false;
            }
            mazeGrid_[r][c] = ch;
        }
    }

    rows_ = rows;
    cols_ = cols;
    originalGrid_ = mazeGrid_;
    findStartAndExit();
    std::cout << "Custom maze accepted.\n";
    return true;
}

void Maze::reset() {
    mazeGrid_ = originalGrid_;
    findStartAndExit();
}

void Maze::display() const {
    std::cout << "\nOriginal Maze\n";
    for (const auto& row : mazeGrid_) {
        for (char ch : row) {
            std::cout << ch << ' ';
        }
        std::cout << '\n';
    }
    std::cout << '\n';
}

bool Maze::isInside(int row, int col) const {
    return row >= 0 && row < rows_ && col >= 0 && col < cols_;
}

bool Maze::isWall(int row, int col) const {
    return isInside(row, col) && mazeGrid_[row][col] == '#';
}

bool Maze::isFree(int row, int col) const {
    return isInside(row, col) && mazeGrid_[row][col] != '#';
}

bool Maze::isStart(int row, int col) const {
    return isInside(row, col) && mazeGrid_[row][col] == 'S';
}

bool Maze::isExit(int row, int col) const {
    return isInside(row, col) && mazeGrid_[row][col] == 'E';
}

const std::vector<std::vector<char>>& Maze::grid() const {
    return mazeGrid_;
}

void Maze::setGrid(const std::vector<std::vector<char>>& grid) {
    mazeGrid_ = grid;
}

std::pair<int, int> Maze::startPosition() const {
    return start_;
}

std::pair<int, int> Maze::exitPosition() const {
    return exit_;
}

int Maze::rows() const {
    return rows_;
}

int Maze::cols() const {
    return cols_;
}

std::string Maze::toString() const {
    std::ostringstream out;
    for (const auto& row : mazeGrid_) {
        for (char ch : row) {
            out << ch;
        }
        out << '\n';
    }
    return out.str();
}

void Maze::findStartAndExit() {
    start_ = {-1, -1};
    exit_ = {-1, -1};
    for (int r = 0; r < rows_; ++r) {
        for (int c = 0; c < cols_; ++c) {
            if (mazeGrid_[r][c] == 'S') {
                start_ = {r, c};
            } else if (mazeGrid_[r][c] == 'E') {
                exit_ = {r, c};
            }
        }
    }
}

std::string Maze::trim(const std::string& input) const {
    std::string output;
    for (char ch : input) {
        if (!std::isspace(static_cast<unsigned char>(ch))) {
            output.push_back(ch);
        }
    }
    return output;
}
