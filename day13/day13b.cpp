#include <iostream>
#include <fstream>
#include <regex>
#include <string>

#include "../timer.h"

namespace {
    using Number = std::int64_t;
    using Machine = std::array< std::array<Number, 3>, 2>;
    constexpr auto A = 0;
    constexpr auto B = 1;
    constexpr auto R = 2;

    // solve pA + qB = R1, sA + tB = R2
    std::size_t Coins( Machine m)
    {
        const auto b = m[1][A] * m[0][B] - m[0][A] * m[1][B];
        if (b == 0)
        {
            std::cout << "not independent\n";
            return 0;
        }

        const auto r = m[1][A] * m[0][R] - m[0][A] * m[1][R];
        if (r % b) return 0;
        const auto bPresses = r / b;
        if (bPresses < 1) return 0;

        const auto remainder = m[0][R] - bPresses * m[0][B];
        if (remainder % m[0][A]) return 0;
        const auto aPresses = remainder ? remainder / m[0][A] : 0;

        return 3 * aPresses + bPresses;
    }
}

int main()
{
    Timer _;
    std::ifstream input{"input13.txt"};
    std::string line;

    const std::regex buttonPattern{"Button\\s+(.):\\s+X\\+(\\d+),\\s+Y\\+(\\d+)"};
    const std::regex prizePattern{"Prize:\\s+X=(\\d+),\\s+Y=(\\d+)"};
    std::smatch match;


    std::size_t sum = 0;
    while (not input.eof())
    {
        Machine machine;
        if (not getline( input, line) or not regex_match( line, match, buttonPattern)) break;
        machine[0][A] = stoi( match[2]);
        machine[1][A] = stoi( match[3]);

        if (not getline( input, line) or not regex_match( line, match, buttonPattern)) break;
        machine[0][B] = stoi( match[2]);
        machine[1][B] = stoi( match[3]);

        if (not getline( input, line) or not regex_match( line, match, prizePattern)) break;
        machine[0][R] = stoi( match[1]) + 10'000'000'000'000ULL;
        machine[1][R] = stoi( match[2]) + 10'000'000'000'000ULL;
        sum += Coins( machine);

        getline( input, line); // eat the empty line
    }

    std::cout << "sum: " << sum << '\n';
}
