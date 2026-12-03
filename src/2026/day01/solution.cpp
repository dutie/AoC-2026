#include "solution.hpp"
#include "common/registry.hpp"
#include "common/utils.hpp"

namespace aoc::y2026 {

std::string Day01::part1(const std::string& input) {
    auto lines = split(input);

    std::unordered_map<std::string, int> idCounts;
    for (const auto& line : split(input)) idCounts[line]++;

    std::vector<std::pair<std::string, int>> v(idCounts.begin(), idCounts.end());
    std::partial_sort(v.begin(), v.begin() + 3, v.end(),
                      [](const auto& a, const auto& b) { return a.second > b.second; });

    long long product = 1;
    for (int i = 0; i < 3; ++i) product *= std::stoll(v[i].first);
    return std::to_string(product);
}

std::string Day01::part2(const std::string& input) {
    auto lines = split(input);
    
    std::unordered_map<std::string, int> idCounts;
    for (const auto& line : split(input)) idCounts[line]++;

    std::vector<std::pair<std::string, int>> v(idCounts.begin(), idCounts.end());
    std::partial_sort(v.begin(), v.begin() + 3, v.end(),
                      [](const auto& a, const auto& b) { return a.second < b.second; });

    long long product = 1;
    for (int i = 0; i < 3; ++i) product *= std::stoll(v[i].first);
    return std::to_string(product);
    
}

REGISTER_SOLUTION(Day01)

} // namespace aoc::y2026
