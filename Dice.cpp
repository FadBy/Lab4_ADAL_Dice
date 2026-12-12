#include "Dice.h"
#include <sstream>
#include <cctype>
#include <algorithm>
#include <charconv>

Dice::Dice() : rng(std::random_device{}()) {}

int Dice::roll(const DiceTerm& term) {
    std::uniform_int_distribution<int> dist(1, term.sides);
    int sum = 0;
    for (int i = 0; i < term.count; ++i) {
        sum += dist(rng);
    }
    return sum + term.modifier;
}

int Dice::roll(const std::vector<DiceTerm>& terms) {
    int total = 0;
    for (const auto& term : terms) {
        total += roll(term);
    }
    return total;
}

int Dice::roll(const std::string& spec) {
    auto terms = parse(spec);
    return roll(terms);
}

static bool parseInt(const std::string& str, int& out) {
    if (str.empty()) return false;
    auto [ptr, ec] = std::from_chars(str.data(), str.data() + str.size(), out);
    return ec == std::errc{} && ptr == str.data() + str.size();
}

std::optional<DiceTerm> Dice::tryParseTerm(const std::string& token) {
    std::string cleaned;
    for (unsigned char c : token) {
        if (!std::isspace(c)) cleaned.push_back(static_cast<char>(c));
    }

    size_t dPos = cleaned.find('d');
    if (dPos == std::string::npos) {
        return std::nullopt;
    }

    std::string countStr = cleaned.substr(0, dPos);
    int count = 1;
    if (!countStr.empty() && !parseInt(countStr, count)) {
        return std::nullopt;
    }

    std::string rest = cleaned.substr(dPos + 1);
    size_t plusPos = rest.find('+');
    size_t minusPos = rest.find('-');

    size_t modPos = std::string::npos;
    char modOp = 0;
    if (plusPos != std::string::npos) {
        modPos = plusPos;
        modOp = '+';
    } else if (minusPos != std::string::npos) {
        modPos = minusPos;
        modOp = '-';
    }

    std::string sidesStr;
    int modifier = 0;
    if (modPos != std::string::npos) {
        sidesStr = rest.substr(0, modPos);
        std::string modStr = rest.substr(modPos + 1);
        if (!parseInt(modStr, modifier)) {
            return std::nullopt;
        }
        if (modOp == '-') modifier = -modifier;
    } else {
        sidesStr = rest;
    }

    if (sidesStr.empty()) {
        return std::nullopt;
    }

    int sides = 0;
    if (!parseInt(sidesStr, sides)) {
        return std::nullopt;
    }

    if (count <= 0 || sides <= 0) {
        return std::nullopt;
    }

    return DiceTerm(count, sides, modifier);
}

DiceTerm Dice::parseTerm(const std::string& token) {
    auto result = tryParseTerm(token);
    if (!result) {
        throw std::invalid_argument("Invalid dice term: " + token);
    }
    return *result;
}

std::optional<std::vector<DiceTerm>> Dice::tryParse(const std::string& spec) {
    std::vector<DiceTerm> terms;
    std::stringstream ss(spec);
    std::string token;

    while (std::getline(ss, token, ',')) {
        bool is_empty = std::all_of(token.begin(), token.end(), ::isspace);
        if (is_empty) {
            continue;
        }

        auto term = tryParseTerm(token);
        if (!term) {
            return std::nullopt;
        }
        terms.push_back(*term);
    }

    return terms;
}

std::vector<DiceTerm> Dice::parse(const std::string& spec) {
    auto result = tryParse(spec);
    if (!result) {
        throw std::invalid_argument("Invalid dice spec: " + spec);
    }
    return *result;
}

std::string Dice::toString(const DiceTerm& term) {
    std::string result;
    result += std::to_string(term.count);
    result += "d" + std::to_string(term.sides);
    if (term.modifier != 0) {
        result += (term.modifier > 0 ? "+" : "") + std::to_string(term.modifier);
    }
    return result;
}

std::string Dice::toString(const std::vector<DiceTerm>& terms) {
    std::string result;
    for (size_t i = 0; i < terms.size(); ++i) {
        if (i > 0) result += ",";
        result += toString(terms[i]);
    }
    return result;
}

bool Dice::validate(const std::string& spec) {
    return tryParse(spec).has_value();
}
