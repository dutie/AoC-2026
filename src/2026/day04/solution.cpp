#include "solution.hpp"
#include "common/registry.hpp"
#include "common/utils.hpp"

namespace aoc::y2026 {

uint32_t fewest_instructions(const std::string& barcode) {
    const size_t barcode_length = barcode.size();
    for (size_t group = 1; group < barcode_length; ++group) {
        std::string slot(group, '?');
        bool ok = true;
        for (size_t i = 0; i < barcode_length && ok; ++i) {
            const char c = barcode[i];
            if (c == '?') continue;
            char& s = slot[i % group];
            if (s == '?') s = c;
            else if (s != c) ok = false;
        }
        if (ok) return group;
    }
    return barcode_length;
}

std::string Day04::part1(const std::string& input) {
    auto lines = split(input);

    uint32_t sumFewest = 0;

    for(auto line : lines) {
        sumFewest += fewest_instructions(line);
    }

    return std::to_string(sumFewest);
}

std::string Day04::part2(const std::string& input) {
    auto lines = split(input);

    std::string clean;
    for (char c : input) {
        if (c != '\n' && c != '\r') clean += c;
    }
    return std::to_string(fewest_instructions(clean));
}

REGISTER_SOLUTION(Day04)

} // namespace aoc::y2026
