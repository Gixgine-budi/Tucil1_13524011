#include "bf_queen_gui.h"

// Forward declarations of static functions from bf_queen.cpp
static std::map<char, ll> incr_count(std::map<char, ll> count,
                                     std::map<char, ll> it_map);
static std::map<char, ll> generate_it_map(std::map<char, ll> count);
static board generate_queen(board b, std::map<char, ll> it_map);
static bool validate_queen(board q);
static board combine_board(board q, board b);

static std::map<char, ll> incr_count(std::map<char, ll> count,
                                     std::map<char, ll> it_map) {
  auto it_count = count.begin();
  auto it_it_map = it_map.begin();

  while (it_it_map != it_map.end()) {
    it_it_map->second++;
    if (it_it_map->second < it_count->second) {
      break;
    }

    it_it_map->second = 0;
    it_it_map++;
    it_count++;
  }

  if (it_it_map == it_map.end())
    it_map.clear();

  return it_map;
}

static std::map<char, ll> generate_it_map(std::map<char, ll> count) {
  std::map<char, ll> it_map;
  for (const std::pair<char, ll> &p : count) {
    it_map[p.first] = 0;
  }
  return it_map;
}

static board generate_queen(board b, std::map<char, ll> it_map) {
  board q;

  ll sizex = b[0].size();
  ll sizey = b.size();

  for (ll i = 0; i < sizey; i++) {
    std::vector<char> row(sizex, ' ');
    q.push_back(row);
  }

  for (ll i = 0; i < sizey; i++) {
    for (ll j = 0; j < sizex; j++) {
      if (!it_map[b[i][j]]) {
        q[i][j] = '#';
        it_map[b[i][j]] = -1;
      } else
        it_map[b[i][j]]--;
    }
  }

  return q;
}

static bool validate_queen(board q) {
  ll sizex = q[0].size();
  ll sizey = q.size();

  // Board must be square
  if (sizex != sizey) return false;

  // Total number of queens must equal n
  ll total_queens = 0;
  for (ll i = 0; i < sizey; i++)
    for (ll j = 0; j < sizex; j++)
      if (q[i][j] == '#') total_queens++;
  if (total_queens != sizey) return false;

  // Check each row has exactly one queen
  for (ll i = 0; i < sizey; i++) {
    ll row_queens = 0;
    for (ll j = 0; j < sizex; j++) {
      if (q[i][j] == '#') row_queens++;
    }
    if (row_queens != 1) return false;
  }

  // Check each column has exactly one queen
  for (ll j = 0; j < sizex; j++) {
    ll col_queens = 0;
    for (ll i = 0; i < sizey; i++) {
      if (q[i][j] == '#') col_queens++;
    }
    if (col_queens != 1) return false;
  }

  for (ll i = 0; i < sizey; i++) {
    for (ll j = 0; j < sizex; j++) {
      if (q[i][j] != '#')
        continue;

      bool horz = true;
      bool vert = true;
      bool corners = true;

      // Check horizontal
      for (ll k = 0; k < sizex; k++) {
        if (k == j)
          continue;
        horz &= (q[i][k] == ' ');
      }

      // Check vertical
      for (ll k = 0; k < sizey; k++) {
        if (k == i)
          continue;
        vert &= (q[k][j] == ' ');
      }

      // Check corners
      if (i - 1 >= 0 and j - 1 >= 0)
        corners &= (q[i - 1][j - 1] == ' ');
      if (i - 1 >= 0 and j + 1 < sizex)
        corners &= (q[i - 1][j + 1] == ' ');
      if (i + 1 < sizey and j - 1 >= 0)
        corners &= (q[i + 1][j - 1] == ' ');
      if (i + 1 < sizey and j + 1 < sizex)
        corners &= (q[i + 1][j + 1] == ' ');

      if (not(horz and vert and corners))
        return false;
    }
  }

  return true;
}

static board combine_board(board q, board b) {
  board new_b = b;
  ll sizex = q[0].size();
  ll sizey = q.size();

  for (ll i = 0; i < sizey; i++) {
    for (ll j = 0; j < sizex; j++) {
      if (q[i][j] == '#')
        new_b[i][j] = '#';
    }
  }

  return new_b;
}

board solve_bf_with_progress(
    board b, int print_interval,
    std::function<void(int, const board &, const board &)> progress_cb,
    ll* total_out, double* time_out) {

  // Non-square boards are immediately unsolvable
  if (b.empty() || b.size() != b[0].size()) {
    std::cout << "Board is not square (" << b.size() << "x" << (b.empty() ? 0 : b[0].size()) << "). Unsolvable." << std::endl;
    if (total_out) *total_out = 0;
    if (time_out) *time_out = 0;
    b.clear();
    return b;
  }

  std::map<char, ll> count = count_color(b);

  // Number of colors must equal n for a valid solution
  ll n = (ll)b.size();
  if ((ll)count.size() != n) {
    std::cout << "Number of colors (" << count.size() << ") != board size (" << n << "). Unsolvable." << std::endl;
    if (total_out) *total_out = 0;
    if (time_out) *time_out = 0;
    b.clear();
    return b;
  }

  std::map<char, ll> it = generate_it_map(count);

  // Calculate total iterations (product of tile counts per color)
  ll total_iterations = 1;
  for (const auto& p : count) {
    total_iterations *= p.second;
  }
  if (total_out) *total_out = total_iterations;

  int i = 0;
  auto start = std::chrono::high_resolution_clock::now();
  board res;

  for (; !it.empty(); it = incr_count(count, it)) {
    i++;
    board q = generate_queen(b, it);

    // Call progress callback with queen-only board
    if (print_interval > 0 && !(i % print_interval)) {
      if (progress_cb) {
        progress_cb(i, b, q);
      }
    }

    if (validate_queen(q)) {
      res = q;
      break;
    }
  }

  auto end = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double, std::milli> duration = end - start;
  if (time_out) *time_out = duration.count();
  std::cout << "Execution time: " << duration.count() << " ms" << std::endl;
  std::cout << "Number of iterations: " << i << std::endl;

  return res;
}
