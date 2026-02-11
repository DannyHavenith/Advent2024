#include <iostream>
#include <fstream>
#include <regex>
#include <string>
#include <utility>

#include "../timer.h"

namespace {
    using Number = int;
    using Machine = std::array< std::array<Number, 3>, 2>;

    // for the magnitude of the numbers in 13a we can "brute force" a solution.
    std::size_t Coins( Machine machine)
    {
        if (machine[0][2]/machine[0][1] > machine[1][2]/machine[1][1])
        {
            swap( machine[0], machine[1]);
        }

        const auto &x = machine[0];
        const auto &y = machine[1];

        for (int b = std::min( 100, x[2]/x[1]); b > 0; --b)
        {
            if ( (x[2] - b * x[1]) % x[0] == 0)
            {
                const auto a = (x[2]  - b * x[1]) /x[0];
                if (a * y[0] + b * y[1] == y[2]) return 3 * a + b;
            }
        }
        return 0;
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
        machine[0][0] = stoi( match[2]);
        machine[1][0] = stoi( match[3]);

        if (not getline( input, line) or not regex_match( line, match, buttonPattern)) break;
        machine[0][1] = stoi( match[2]);
        machine[1][1] = stoi( match[3]);

        if (not getline( input, line) or not regex_match( line, match, prizePattern)) break;
        machine[0][2] = stoi( match[1]);
        machine[1][2] = stoi( match[2]);
        sum += Coins( machine);

        getline( input, line); // eat the empty line
    }

    std::cout << "sum: " << sum << '\n';
}
