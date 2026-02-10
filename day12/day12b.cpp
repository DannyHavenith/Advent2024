#include <cassert>
#include <cctype>
#include <deque>
#include <fstream>
#include <iostream>
#include <map>
#include <ranges>
#include <set>
#include <string>
#include <vector>
#include "../timer.h"

namespace {
    using Map = std::vector<std::string>;
    using Number = std::uint8_t;
    using Offset = std::array< std::int8_t, 2>;
    using OffsetPlusFirstDimension = std::array< std::int8_t, 3>;
    using FenceMap = std::map< OffsetPlusFirstDimension, std::set<int>>;

    std::size_t CountStretches( const std::set<int> positions)
    {
        auto pos = positions.begin();
        assert( pos != positions.end());
        std::size_t stretchCount = 1;
        auto lastPos = *pos;
        ++pos;
        for (;pos != positions.end(); ++pos)
        {
            if (*pos != lastPos + 1) ++stretchCount;
            lastPos = *pos;
        }
        return stretchCount;
    }

    std::size_t CountSides( const FenceMap &fences)
    {
        std::size_t sides = 0;
        for ( const auto &line : fences)
        {
            sides += CountStretches( line.second);
        }
        return sides;
    }

    std::size_t AreaCost( Map &map, std::size_t row, std::size_t column, std::size_t rows, std::size_t columns)
    {
        constexpr std::array<Offset, 4> offsets = {{
                    { - 1, 0},
                    {0, - 1},
                    {0, 1},
                    {1, 0}}};

        const auto marker = map[row][column];
        const auto replacement = std::tolower( marker);
        if (marker == replacement) return 0;

        std::deque< std::pair<Number, Number>> backlog{{row, column}};
        std::size_t area = 0;

        FenceMap fences;
        while (not backlog.empty())
        {
            const auto [centerRow, centerColumn] = backlog.front();
            backlog.pop_front();

            if (map[centerRow][centerColumn] != marker) continue; // we've been here already
            map[centerRow][centerColumn] = replacement;
            ++area;

            for (const auto &[rOffset,cOffset] : offsets)
            {
                Number c = centerColumn + cOffset;
                Number r = centerRow + rOffset;
                if ( c >= columns or r >= rows)
                {
                    fences[{rOffset, cOffset, static_cast<std::int8_t>(rOffset * centerRow + cOffset * centerColumn)}].insert(rOffset * centerColumn + cOffset * centerRow);
                }
                else
                {
                    if (map[r][c] == marker)
                    {
                        backlog.emplace_back(r, c);
                    }
                    else if (map[r][c] != replacement)
                    {
                        fences[{rOffset, cOffset, static_cast<std::int8_t>(rOffset * centerRow + cOffset * centerColumn)}].insert(rOffset * centerColumn + cOffset * centerRow);
                    }
                }
            }
        }
        return area * CountSides( fences);
    }
}

int main()
{
    Timer _;
    std::ifstream input{"input12.txt"};
    std::string line;

    Map map;
    while (getline( input, line))
    {
        map.push_back( std::move(line));
    }
    assert( not map.empty());

    const auto rows = map.size();
    const auto columns = map[0].size();

    std::size_t sum = 0;
    for ( const auto [row, column] : std::views::cartesian_product( std::views::iota(0u, rows), std::views::iota(0u,columns)))
    {
        sum += AreaCost( map, row, column, rows, columns);
    }

    std::cout << "sum: " << sum << '\n';
}
