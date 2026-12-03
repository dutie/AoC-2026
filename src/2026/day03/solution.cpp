#include "solution.hpp"
#include "common/registry.hpp"
#include "common/utils.hpp"
#include <algorithm>

namespace aoc::y2026 {

struct Point {
    int x;
    int y;
};

struct Line {
    Point start;
    Point end;
    int horizontalDistance() const {
        return std::abs(start.x - end.x);
    }
};

std::string Day03::part1(const std::string& input) {
    auto lines = split(input);
    int result = 0;

    int rows = static_cast<int>(lines.size());
    int cols = static_cast<int>(lines[0].size());

    for (int top = 0; top < rows; ++top) {
        for (int left = 0; left < cols; ++left) {
            if (lines[top][left] != '#') {
                continue;
            }

            for (int side = 1; top + side < rows; ++side) {
                const int right = left + side;
                const int bottom = top + side;
                if (right >= cols ||
                    bottom >= rows) {
                    break;
                }
                if (lines[top][right] == '#' &&
                    lines[bottom][left] == '#' &&
                    lines[bottom][right] == '#') {
                    ++result;
                }
            }
        }
    }

    return std::to_string(result);
}

std::string Day03::part2(const std::string& input) {
    auto lines = split(input);
    int result = 0;

    int rows = static_cast<int>(lines.size());
    int cols = static_cast<int>(lines[0].size());

    for (int top = 0; top < rows; ++top) {
        for (int left = 0; left < cols; ++left) {
            if (lines[top][left] != '#') {
                continue;
            }

            const int maxDx = std::min(rows - top - 1, cols - left - 1);
            for (int dx = 1; dx <= maxDx; ++dx) {
                const int maxDy = std::min(left, rows - top - dx - 1);
                for (int dy = 0; dy <= maxDy; ++dy) {
                    const int x1 = left + dx;
                    const int y1 = top + dy;
                    const int x2 = left - dy;
                    const int y2 = top + dx;
                    const int x3 = left + dx - dy;
                    const int y3 = top + dx + dy;

                    if (lines[y1][x1] == '#' &&
                        lines[y2][x2] == '#' &&
                        lines[y3][x3] == '#') {
                        ++result;
                    }
                }
            }
        }
    }

    return std::to_string(result);
}

REGISTER_SOLUTION(Day03)

} // namespace aoc::y2026
