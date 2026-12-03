#include "solution.hpp"
#include "common/registry.hpp"
#include "common/utils.hpp"

namespace aoc::y2026 {

    // order: roygbv => 0,1,2,3,4,5

std::string Day02::part1(const std::string& input) {
    int instruction = 0;
    int number_of_steps = 0;
    for (char c : input) {
        int color;
        switch (c) {
            case 'r': color = 0; break;
            case 'o': color = 1; break;
            case 'y': color = 2; break;
            case 'g': color = 3; break;
            case 'b': color = 4; break;
            case 'v': color = 5; break;
            default: continue;
        }
        number_of_steps += (color - instruction + 5) % 6 + 1;
        instruction = color;
    }
    return std::to_string(number_of_steps);
}

// best case is 6 per instruction (if we have all r for instance): 6n
// worst case is 11 per instruction (if we have all v for instance), so we are k places behind our best case per instruction.
// total is then the sum of all these "stepbacks" + 6n (we call this sum m)
// r v b g y o
// 0 1 2 3 4 5 (places behind r)

std::string Day02::part2(const std::string& input) {
    int n = 0, m = 6;
    for (char c : input) {
        switch (c) {
            case 'r': break;
            case 'o': m = std::min(m, 1); break;
            case 'y': m = std::min(m, 2); break;
            case 'g': m = std::min(m, 3); break;
            case 'b': m = std::min(m, 4); break;
            case 'v': m = std::min(m, 5); break;
            default: continue;
        }
        n++;
    }
    return std::to_string(6 * n - 6 + m);
}

REGISTER_SOLUTION(Day02)

} // namespace aoc::y2026
