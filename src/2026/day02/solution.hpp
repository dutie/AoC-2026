#pragma once

#include "common/solution.hpp"

namespace aoc::y2026 {

class Day02 : public Solution {
public:
    std::string part1(const std::string& input) override;
    std::string part2(const std::string& input) override;
    
    int year() const override { return 2026; }
    int day() const override { return 2; }
};

} // namespace aoc::y2026
