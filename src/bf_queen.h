#ifndef BF_QUEEN
#define BF_QUEEN

#include <bits/stdc++.h>
#include "input.h"
using ll = long long;

/**
 * @brief               count how many tiles each color have.
 * @param b             clean board
 * @return              std::map<char, ll> for <color>: <number of tiles>.
 */
std::map<char, ll> count_color(board b);

/**
 * @brief               solve queen's board using brute force.
 * @param b             clean board.
 * @return              new board with markings of valid queen position. If no valid 
 *                      position are found, returns empty board.
 */
board solve_bf(board b);

/**
 * @brief               print an entire board to stdio.
 * @param b             the board.
 * 
 * @note                for debugging use only.
 */
void print_board(board b);

#endif