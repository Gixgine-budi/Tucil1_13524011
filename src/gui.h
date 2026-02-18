#ifndef GUI_H
#define GUI_H

#include "input.h"
#include <functional>
#include <string>

using ll = long long;

/**
 * @brief Structure to hold GUI state
 */
struct GUIState {
  char input_file[256] = "";
  char output_text_file[256] = "output.txt";
  char output_image_file[256] = "output.png";
  char queen_image_file[256] = "queen.png";
  int tile_count = 5;
  int print_interval = 1000;
  int is_image_input = 0;
  bool solving = false;
  bool solved = false;
  bool has_solution = false;

  board original_board;
  board solution_board;

  int current_iteration = 0;
  ll total_iterations = 0;
  double execution_time_ms = 0.0;
  float progress = 0.0f;
  std::string status_message = "Ready";

  // For displaying intermediate progress
  board current_attempt;
  bool show_progress = false;
};

/**
 * @brief               Initialize and run the GUI application
 * @return              0 on success, non-zero on error
 */
int run_gui();

/**
 * @brief               Callback for solve button with progress updates
 * @param state         GUI state
 * @param progress_cb   Callback function for progress updates
 */
void solve_with_gui(
    GUIState &state,
    std::function<void(int, const board &, const board &)> progress_cb);

#endif
