#include <cassert>
#include <deque>
#include <fstream>
#include <iostream>
#include <map>
#include <ranges>
#include <set>
#include <string>
#include <thread>
#include <vector>


#include "../timer.h"

namespace {
    using Map = std::vector<std::string>;
    using Position = std::pair< std::uint8_t, std::uint8_t>;
    using Positions = std::deque<Position>;
    using PositionToAccessiblePeaks = std::map<Position, std::set<std::uint8_t>>;

    void PrintCell( const char *color, char cell)
    {
        constexpr auto noColor = "\033[0m";
        std::cout << color << cell << noColor;
    }

    void PrintCell( std::set<std::uint8_t> peaks, char cell, bool isHot = false)
    {

        const char *colors[][2] = {
            {"\033[1;31m", "\033[1;41m"},
            {"\033[1;32m", "\033[1;42m"},
            {"\033[1;33m", "\033[1;43m"},
            {"\033[1;34m", "\033[1;44m"},
            {"\033[1;35m", "\033[1;45m"},
            {"\033[1;36m", "\033[1;46m"},
            {"\033[1;37m", "\033[1;47m"},
        };

        if (peaks.empty())
        {
            std::cout << cell;
        }
        else
        {
            PrintCell( colors[ *peaks.begin() % 6][isHot], cell);
        }
    }

    void PrintMapProgress( const Map &map, const PositionToAccessiblePeaks &oldPositions, const PositionToAccessiblePeaks &newPositions, const PositionToAccessiblePeaks &peakPositions)
    {
        static PositionToAccessiblePeaks pathPositions;
        pathPositions.insert( oldPositions.begin(), oldPositions.end());

        // clear screen
        // std::cout << "\033[2J";

        // top of screen
        std::cout << "\033[1;1H";
        for ( auto row = 0u; row < map.size(); ++row)
        {
            for ( auto column = 0u; column < map[row].size(); ++column)
            {
                const auto pos = std::make_pair(row, column);
                if ( newPositions.contains(pos))
                {
                    PrintCell( newPositions.at(pos), map[row][column], true);
                }
                else if ( peakPositions.contains(pos))
                {
                    PrintCell( peakPositions.at(pos), map[row][column], true);
                }
                else if ( oldPositions.contains(pos))
                {
                    PrintCell( oldPositions.at(pos), map[row][column]);
                }
                else if ( pathPositions.contains(pos))
                {
                    PrintCell( pathPositions.at(pos), map[row][column], false);
                }
                else
                {
                    PrintCell("", map[row][column]);
                }
            }
            std::cout << '\n';
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(400));
    }
}

int main( int argc, char **)
{
    Timer _;
    const bool animate = argc > 1;
    std::ifstream input{"input10.txt"};
    std::string line;

    Map map;
    Positions backlog;

    PositionToAccessiblePeaks peaksAccessibleFrom;
    std::size_t rows = 0;
    std::uint8_t peakCounter = 0;

    // Read map, give each peak a unique number and register that (obviously) that
    // peak is accessible from its location.
    while (getline( input, line))
    {
        for (auto column = 0u; column < line.size(); ++column)
        {
            if (line[column] == '9')
            {
                peaksAccessibleFrom[{rows, column}] = {peakCounter++};
            }
        }
        map.push_back(std::move( line));
        ++rows;
    }

    assert( not map.empty());
    const auto columns = map[0].size();
    const PositionToAccessiblePeaks peakPositions = {};
    if (animate) PrintMapProgress( map, peaksAccessibleFrom, peaksAccessibleFrom, peakPositions);
    for ( auto nextLevel = '8'; nextLevel >= '0'; --nextLevel)
    {
        // At this point:
        //
        // `peaksAccessibleFrom` contains the positions of all tiles of level
        // `nextLevel + 1` that have access to a peak and their corresponding
        // value is the set of peaks (unique peak ids) reachable from that tile.
        PositionToAccessiblePeaks peaksAccessibleFromLowerLevel;
        for ( const auto &[pos,  reachablePeaks] : peaksAccessibleFrom)
        {
            const auto &[row, column] = pos;

            // for this tile of level nextLevel + 1, search for neighbours of level nextLevel.
            for ( const auto &[peekRow, peekColumn] :
                {std::pair<std::uint8_t, std::uint8_t>{row-1, column},{row,column-1},{row,column + 1},{row+1, column}, })
            {
                if (peekRow < rows and peekColumn < columns and map[peekRow][peekColumn] == nextLevel)
                {
                    peaksAccessibleFromLowerLevel[{peekRow, peekColumn}].insert( reachablePeaks.begin(), reachablePeaks.end());
                }
            }
        }
        if (animate) PrintMapProgress( map, peaksAccessibleFrom, peaksAccessibleFromLowerLevel, peakPositions);
        peaksAccessibleFrom = std::move( peaksAccessibleFromLowerLevel);
    }

    std::size_t sum = 0;
    for (const auto &[ ignored, reachablePeaks] : peaksAccessibleFrom)
    {
        sum += reachablePeaks.size();
    }

    std::cout << "sum: " << sum << '\n';
}
