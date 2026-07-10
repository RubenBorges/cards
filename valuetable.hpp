#pragma once

#include <array>

constexpr std::array<int, 256> make_value_map()
{
    std::array<int, 256> table{};

    table['2'] = 2;
    table['3'] = 3;
    table['4'] = 4;
    table['5'] = 5;
    table['6'] = 6;
    table['7'] = 7;
    table['8'] = 8;
    table['9'] = 9;
    table['T'] = 10;
    table['J'] = 10;
    table['Q'] = 10;
    table['K'] = 10;
    table['A'] = 11;

    return table;
}

inline constexpr auto deck_value_map = make_value_map();