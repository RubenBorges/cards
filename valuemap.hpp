#pragma once
#include <map>
//------------------------------------------------------------//
// THIS SECTION IS FOR VALUE MAPPING DIFFERENT TYPES OF CARDS //
//------------------------------------------------------------//

// Standard 52 Card Deck Value Map
static std::map<const char, const int> deck_value_map = {
    {'2', 2}, {'3', 3},  {'4', 4},  {'5', 5},  {'6', 6},  {'7', 7}, {'8', 8},
    {'9', 9}, {'T', 10}, {'J', 10}, {'Q', 10}, {'K', 10}, {'A', 11}};

//-----------------------------------------------------------//
