#ifndef INPUT_H
#define INPUT_H

#include <bits/stdc++.h>
using ll = long long;

// game board
typedef std::vector<std::vector<char>> board;

/**
 * @brief               verify board size.
 * @param raw_input     raw input config from file.
 * @return              tuple of the form (bool valid, ll sizex, ll sizey) with
 * the default value of sizex and sizey be -1.
 */
std::tuple<bool, ll, ll> verify_board(board &raw_input);

/**
 * @brief               get the initial board config.
 * @param file_name     input file name.
 * @return              the initial board config, returns empty vector if
 * invalid.
 */

board get_board(std::string file_name);

#endif