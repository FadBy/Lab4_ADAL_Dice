#include "Dice.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <iomanip>
#include <string>

void testRolls() {
    Dice dice;
    std::cout << "=== Basic Roll Tests ===" << std::endl;

    std::vector<std::string> specs = {
        "1d6",
        "2d6",
        "3d6",
        "1d10",
        "2d10",
        "3d10",
        "2d6+2",
        "3d10-1",
        "1d20+5,2d8",
        "4d6,2d10+3"
    };

    for (const auto& spec : specs) {
        if (Dice::validate(spec)) {
            auto terms = Dice::parse(spec);
            std::cout << spec << " -> parsed: " << Dice::toString(terms) << std::endl;
            int sum = 0;
            for (int i = 0; i < 5; ++i) {
                int roll = dice.roll(spec);
                sum += roll;
                std::cout << "  Roll " << i+1 << ": " << roll << std::endl;
            }
            std::cout << "  Average: " << sum / 5.0 << std::endl;
        } else {
            std::cout << spec << " -> INVALID" << std::endl;
        }
        std::cout << std::endl;
    }
}

void distributionTest(const std::string& csvPath) {
    Dice dice;
    const int ROLLS = 100000;
    std::cout << "=== Distribution Tests (" << ROLLS << " rolls each) ===" << std::endl;

    std::ofstream csv(csvPath);
    if (!csv) {
        std::cerr << "Failed to open CSV file for writing: " << csvPath << std::endl;
        return;
    }
    csv << "spec,value,count,probability\n";
    csv << std::fixed << std::setprecision(6);

    std::vector<std::string> specs = {"1d6", "2d6", "3d6", "1d10", "2d10", "3d10"};

    for (const auto& spec : specs) {
        auto terms = Dice::parse(spec);

        int minValue = 0;
        int maxValue = 0;
        for (const auto& term : terms) {
            minValue += term.count + term.modifier;
            maxValue += term.count * term.sides + term.modifier;
        }

        std::map<int, int> freq;
        for (int i = 0; i < ROLLS; ++i) {
            freq[dice.roll(terms)]++;
        }

        std::cout << "\n" << spec << ":" << std::endl;
        std::cout << "Value | Count | Probability" << std::endl;
        std::cout << "------|-------|------------" << std::endl;

        for (int val = minValue; val <= maxValue; ++val) {
            auto it = freq.find(val);
            int count = (it == freq.end() ? 0 : it->second);
            double prob = static_cast<double>(count) / ROLLS;

            std::cout << std::setw(5) << val << " | " << std::setw(5) << count
                      << " | " << std::fixed << std::setprecision(2) << prob * 100.0 << "%" << std::endl;

            csv << spec << ',' << val << ',' << count << ',' << prob << '\n';
        }
    }

    std::cout << "\nCSV written to: " << csvPath << std::endl;
}

int main(int argc, char* argv[]) {
    std::string csvPath = (argc > 1) ? argv[1] : "distributions.csv";
    testRolls();
    distributionTest(csvPath);
    return 0;
}
