/*
    Chat GPT was used to generate this code, the prompt used to generate the code was all of the details including the sample run on the Lab12 assignment page put on thinking mode 
    all sections of the code are AI generated 
*/

#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>
#include <cmath>
#include <cfloat>
#include <limits>

static const double INVALID = -999999.99;

bool isDigitChar(char c) {
    return c >= '0' && c <= '9';
}

bool isPotentialStart(const std::string& s, std::size_t i) {
    if (i >= s.size()) return false;

    char c = s[i];

    if (isDigitChar(c)) return true;

    if (c == '.') {
        return (i + 1 < s.size() && isDigitChar(s[i + 1]));
    }

    if (c == '+' || c == '-') {
        if (i + 1 >= s.size()) return false;

        char n1 = s[i + 1];
        if (isDigitChar(n1)) return true;

        if (n1 == '.' && i + 2 < s.size() && isDigitChar(s[i + 2])) {
            return true;
        }
    }

    return false;
}

bool parseNumberAt(const std::string& s, std::size_t start, std::size_t& end, long double& out) {
    std::size_t i = start;
    std::size_t n = s.size();

    int sign = 1;
    if (s[i] == '+' || s[i] == '-') {
        sign = (s[i] == '-') ? -1 : 1;
        ++i;
    }

    bool digitsBeforeDot = false;
    bool digitsAfterDot = false;

    long double intPart = 0.0L;
    int digitCount = 0;

    while (i < n && isDigitChar(s[i])) {
        digitsBeforeDot = true;
        intPart = intPart * 10.0L + (s[i] - '0');
        ++digitCount;
        ++i;
    }

    if (digitCount > 18) {
        return false;
    }

    long double fracPart = 0.0L;
    long double fracScale = 1.0L;

    if (i < n && s[i] == '.') {
        ++i;
        while (i < n && isDigitChar(s[i])) {
            digitsAfterDot = true;
            fracPart = fracPart * 10.0L + (s[i] - '0');
            fracScale *= 10.0L;
            ++i;
        }
    }

    if (!digitsBeforeDot && !digitsAfterDot) {
        return false;
    }

    long double base = intPart;
    if (digitsAfterDot) {
        base += fracPart / fracScale;
    }

    long double result = sign * base;

    if (i < n && (s[i] == 'e' || s[i] == 'E')) {
        ++i;

        int expSign = 1;
        if (i < n && (s[i] == '+' || s[i] == '-')) {
            expSign = (s[i] == '-') ? -1 : 1;
            ++i;
        }

        if (i >= n || !isDigitChar(s[i])) {
            return false; // missing exponent digits
        }

        long double expValue = 0.0L;
        while (i < n && isDigitChar(s[i])) {
            expValue = expValue * 10.0L + (s[i] - '0');
            ++i;
        }

        if (base == 0.0L) {
            out = 0.0L;
            end = i;
            return true;
        }

        long double scale = std::pow(10.0L, expSign * expValue);
        result = sign * base * scale;
    }

    if (!std::isfinite(result) || std::fabs(result) > static_cast<long double>(DBL_MAX)) {
        return false;
    }

    out = result;
    end = i;
    return true;
}

double extractNumeric(const std::string& str) {
    bool foundOneValidNumber = false;
    long double value = 0.0L;

    for (std::size_t i = 0; i < str.size(); ) {
        if (isPotentialStart(str, i)) {
            std::size_t end = i;
            long double parsed = 0.0L;

            if (!parseNumberAt(str, i, end, parsed)) {
                return INVALID;
            }

            if (foundOneValidNumber) {
                return INVALID; // more than one numeric token
            }

            foundOneValidNumber = true;
            value = parsed;
            i = end;
        } else {
            ++i;
        }
    }

    if (!foundOneValidNumber) {
        return INVALID;
    }

    return static_cast<double>(value);
}

int main() {
    std::string input;

    while (true) {
        std::cout << "Enter a string (or 'END' to quit): ";
        if (!std::getline(std::cin, input)) {
            break;
        }

        if (input == "END") {
            std::cout << "Program terminated.\n";
            break;
        }

        double result = extractNumeric(input);

        if (result == INVALID) {
            std::cout << "Invalid input: no valid floating-point number found\n";
        } else {
            std::cout << std::fixed << std::setprecision(4);
            std::cout << "Extracted number: " << result << "\n";
        }
    }

    return 0;
}