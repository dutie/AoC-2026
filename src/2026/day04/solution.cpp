#include "solution.hpp"
#include "common/registry.hpp"
#include "common/utils.hpp"

namespace aoc::y2026 {
    
uint32_t fewest_instructions(const std::string& barcode) {
    uint32_t fewest = 0;

    size_t barcode_length = barcode.size(); // max cost

    for (size_t group = 1; group <= barcode_length; ++group) {
        bool is_consistent = true;
        for (size_t i = 0; i<barcode_length; ++i){
            for(size_t j = 0; j < barcode_length; ++j){
                if(i + (j*group) >= barcode_length){
                    break;
                }
                if(barcode[i] == '?' || barcode[(i+(j*group))] == '?'){
                    continue;
                }
                if(barcode[i] != barcode[(i+(j*group))]){
                    is_consistent = false;
                    break;
                }
            }
        }
        if (is_consistent){
            return group;
        }
    }


    return fewest;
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

    uint32_t sumFewest = 0;
    std::string clean = "";

    for(auto line : lines) {

        line.erase(std::remove(line.begin(), line.end(), '\n'), line.cend());
        clean.append(line);
    }
    sumFewest = fewest_instructions(clean);

    return std::to_string(sumFewest);
}

REGISTER_SOLUTION(Day04)

} // namespace aoc::y2026
