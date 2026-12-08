#include "solution.hpp"
#include "common/registry.hpp"
#include "common/utils.hpp"
#include <unordered_set>

namespace aoc::y2026 {

enum class ButtonKind { Append, Mult, Div, Replace, Oct, Bksp };

struct Button {
    ButtonKind kind;
    uint64_t buttonNumber = 0;
    std::string digits;
    std::string from;
    std::string to;
};

Button parseButton(std::string token) {
    while (!token.empty() && std::isspace(static_cast<unsigned char>(token.back()))) {
        token.pop_back();
    }
    while (!token.empty() && std::isspace(static_cast<unsigned char>(token.front()))) {
        token.erase(token.begin());
    }

    std::string body = token.substr(1, token.size() - 2);
    size_t arrowPos = body.find("->");
    Button button;

    if (body == "oct") {
        button.kind = ButtonKind::Oct;
    } else if (body == "bksp") {
        button.kind = ButtonKind::Bksp;
    } else if (arrowPos != std::string::npos) {
        button.kind = ButtonKind::Replace;
        button.from = body.substr(0, arrowPos);
        button.to = body.substr(arrowPos + 2);
    } else if (body[0] == '*') {
        button.kind = ButtonKind::Mult;
        button.buttonNumber = std::stoull(body.substr(1));
    } else if (body[0] == '/') {
        button.kind = ButtonKind::Div;
        button.buttonNumber = std::stoull(body.substr(1));
    } else {
        button.kind = ButtonKind::Append;
        button.digits = body;
    }

    return button;
}

uint64_t doPress(uint64_t curNumber, const Button& button) {
    uint64_t resNumber = curNumber;

    if (button.kind == ButtonKind::Append) {
        if (resNumber == 0) {
            resNumber = std::stoull(button.digits);
        } else {
            resNumber = std::stoull(std::to_string(resNumber) + button.digits);
        }
    }

    if (button.kind == ButtonKind::Mult) {
        resNumber *= button.buttonNumber;
    }

    if (button.kind == ButtonKind::Div) {
        resNumber /= button.buttonNumber;
    }

    if (button.kind == ButtonKind::Oct) {
        std::string octString = "";
        uint64_t remaining = resNumber;
        do {
            octString += static_cast<char>('0' + remaining % 8);
            remaining /= 8;
        } while (remaining > 0);
        std::reverse(octString.begin(), octString.end());
        resNumber = std::stoull(octString);
    }

    if (button.kind == ButtonKind::Bksp) {
        std::string numString = std::to_string(resNumber);
        numString.pop_back();
        if (numString.empty()) {
            resNumber = 0;
        } else {
            resNumber = std::stoull(numString);
        }
    }

    if (button.kind == ButtonKind::Replace) {
        std::string numString = std::to_string(resNumber);
        std::string resString = "";
        size_t i = 0;
        while (i < numString.size()) {
            if (numString.compare(i, button.from.size(), button.from) == 0) {
                resString += button.to;
                i += button.from.size();
            } else {
                resString += numString[i];
                ++i;
            }
        }
        resNumber = std::stoull(resString);
    }

    return resNumber;
}

std::string Day05::part1(const std::string& input) {
    auto lines = split(input, ' ');

    std::vector<Button> buttons;
    for (size_t i = 0; i < lines.size(); ++i) {
        if (lines[i].find('[') != std::string::npos) {
            buttons.push_back(parseButton(lines[i]));
        }
    }

    std::unordered_set<uint64_t> seenNumbersSet;
    uint64_t curNumber1 = 0;
    uint64_t curNumber2 = 0;
    uint64_t curNumber3 = 0;
    size_t totalButtons = buttons.size();

    seenNumbersSet.insert(0); // no presses

    for (size_t press1 = 0; press1 < totalButtons; ++press1) {
        curNumber1 = doPress(0, buttons[press1]);
        seenNumbersSet.insert(curNumber1);
        for (size_t press2 = 0; press2 < totalButtons; ++press2) {
            curNumber2 = doPress(curNumber1, buttons[press2]);
            seenNumbersSet.insert(curNumber2);
            for (size_t press3 = 0; press3 < totalButtons; ++press3) {
                curNumber3 = doPress(curNumber2, buttons[press3]);
                seenNumbersSet.insert(curNumber3);
            }
        }
    }

    uint64_t result = 0;
    for (const auto& num : seenNumbersSet) {
        result += num;
    }

    return std::to_string(result);
}
uint64_t doPressLimit(uint64_t curNumber, const Button& button) {
    uint64_t resNumber = curNumber;

    if (button.kind == ButtonKind::Append) {
        if (resNumber == 0) {
            resNumber = std::stoull(button.digits);
        } else {
            resNumber = std::stoull(std::to_string(resNumber) + button.digits);
        }
    }

    if (button.kind == ButtonKind::Mult) {
        resNumber *= button.buttonNumber;
    }

    if (button.kind == ButtonKind::Div) {
        resNumber /= button.buttonNumber;
    }

    if (button.kind == ButtonKind::Oct) {
        std::string octString = "";
        uint64_t remaining = resNumber;
        do {
            octString += static_cast<char>('0' + remaining % 8);
            remaining /= 8;
        } while (remaining > 0);
        std::reverse(octString.begin(), octString.end());
        resNumber = std::stoull(octString);
    }

    if (button.kind == ButtonKind::Bksp) {
        std::string numString = std::to_string(resNumber);
        numString.pop_back();
        if (numString.empty()) {
            resNumber = 0;
        } else {
            resNumber = std::stoull(numString);
        }
    }


    if (button.kind == ButtonKind::Replace) {
        std::string numString = std::to_string(resNumber);
        std::string resString = "";
        size_t i = 0;
        while (i < numString.size()) {
            if (numString.compare(i, button.from.size(), button.from) == 0) {
                resString += button.to;
                i += button.from.size();
            } else {
                resString += numString[i];
                ++i;
            }
        }
        resNumber = std::stoull(resString);
    }
    if (resNumber > 9999){
        return curNumber;
    }

    return resNumber;
}


std::string Day05::part2(const std::string& input) {
    auto lines = split(input, ' ');

    std::vector<Button> buttons;
    for (size_t i = 0; i < lines.size(); ++i) {
        if (lines[i].find('[') != std::string::npos) {
            buttons.push_back(parseButton(lines[i]));
        }
    }

    std::unordered_set<uint64_t> seenNumbersSet;
    std::vector<uint64_t> frontier;

    seenNumbersSet.insert(0);
    frontier.push_back(0);

    while (!frontier.empty()) {
        std::vector<uint64_t> next;
        for (size_t i = 0; i < frontier.size(); ++i) {
            for (size_t j = 0; j < buttons.size(); ++j) {
                uint64_t newNumber = doPressLimit(frontier[i], buttons[j]);
                if (seenNumbersSet.insert(newNumber).second) {
                    next.push_back(newNumber);
                }
            }
        }
        frontier = next;
    }

    uint64_t sum = 0;
    for (uint64_t v : seenNumbersSet) sum += v;
    return std::to_string(sum);
}

REGISTER_SOLUTION(Day05)

} // namespace aoc::y2026
