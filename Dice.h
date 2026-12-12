#ifndef DICE_H
#define DICE_H

#include <string>
#include <vector>
#include <random>
#include <optional>

struct DiceTerm {
    int count;
    int sides;
    int modifier;

    DiceTerm(int c = 1, int s = 6, int m = 0) : count(c), sides(s), modifier(m) {}
};

class Dice {
public:
    Dice();
    int roll(const std::string& spec);
    int roll(const std::vector<DiceTerm>& terms);
    int roll(const DiceTerm& term);

    static std::optional<std::vector<DiceTerm>> tryParse(const std::string& spec);
    static std::vector<DiceTerm> parse(const std::string& spec);
    static std::optional<DiceTerm> tryParseTerm(const std::string& token);
    static DiceTerm parseTerm(const std::string& token);
    static std::string toString(const DiceTerm& term);
    static std::string toString(const std::vector<DiceTerm>& terms);
    static bool validate(const std::string& spec);

private:
    std::mt19937 rng;
};

#endif
