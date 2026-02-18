#ifndef BF_QUEEN_GUI_H
#define BF_QUEEN_GUI_H

#include "bf_queen.h"
#include <functional>

using ll = long long;

/**
 * @brief                Solve queen's board using brute force with progress
 * callback.
 * @param b              Clean board.
 * @param print_interval Number of iterations between progress updates.
 * @param progress_cb    Callback function called every print_interval
 * iterations. Parameters: (iteration_number, original_board, queen_board)
 * @param total_out      Output: total worst-case iterations.
 * @param time_out       Output: execution time in milliseconds.
 * @return               New board with markings of valid queen position. If no
 * valid position are found, returns empty board.
 */
board solve_bf_with_progress(
    board b, int print_interval,
    std::function<void(int, const board &, const board &)> progress_cb,
    ll* total_out = nullptr, double* time_out = nullptr);

#endif
