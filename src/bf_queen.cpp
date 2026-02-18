#include "bf_queen.h"

/**
 * @brief               prints map<char, ll> to stdio.
 * @param m             the map.
 * 
 * @note                for debugging use only.
 */
static void print_map(std::map<char, ll> m){
	for(const std::pair<char, ll>& p : m){
		std::cout << p.first << ':' << p.second << std::endl;
	}
}

void print_board(board b){
	for(std::vector<char>& row : b){
		for(char& c : row){
			std::cout << c;
		}
		std::cout << std::endl;
	}
}

std::map<char, ll> count_color(board b){
	std::map<char, ll> count;
	for(std::vector<char>& row : b){
		for(char& c : row){
			if(!count.count(c)) count[c] = 1;
			else count[c]++;
		}
	}

	return count;
}

/**
 * @brief               helper function for solve_bf(board b). It increments it_map.
 * @param count         color counting on board b.
 * @param it_map        map representing the current iteration.
 * @return              map for <color>: <nth tile of this color>. If the current
 *                      iteration exceed the maximum iteration, return empty map.
 */
static std::map<char, ll> incr_count(std::map<char, ll> count, std::map<char, ll> it_map){
	auto it_count  = count.begin();
	auto it_it_map = it_map.begin();


	while(it_it_map != it_map.end()){
		it_it_map->second++;
		if(it_it_map->second < it_count->second){
			break;
		}
		
		it_it_map->second = 0;
		it_it_map++;
		it_count++;
	}

	if(it_it_map == it_map.end()) it_map.clear();

	// std::cout << "================= PRINT IT ================\n";
	// print_map(it_map);
	// std::cout << "===========================================\n";
	return it_map;	
}

/**
 * @brief               helper function for solve_bf(board b). It generates it_map.
 * @param count         color counting on board b.
 * @return              map with the same keys as count, but with values equal 0.
 */
static std::map<char, ll> generate_it_map(std::map<char, ll> count){
	std::map<char, ll> it_map;
	for(const std::pair<char, ll>& p : count){
		it_map[p.first] = 0;
	}
	return it_map;
}

/**
 * @brief               helper function for solve_bf(board b). It generates queen-only
 *                      boards based on it_map.
 * @param b             clean board.
 * @param it_map        iterator map for b.
 * @return              queen-only board. The character is either '#' or ' '.
 */
static board generate_queen(board b, std::map<char, ll> it_map){
	board q;

	ll sizex = b[0].size();
	ll sizey = b.size();

	for(ll i = 0; i < sizey; i++){
		std::vector<char> row(sizex, ' ');
		q.push_back(row);
	}

	for(ll i = 0; i < sizey; i++){
		for(ll j = 0; j < sizex; j++){
			if(!it_map[b[i][j]]){
				q[i][j] = '#';
				it_map[b[i][j]] = -1;
			}
			else it_map[b[i][j]]--;
		}
	}

	// std::cout << "=============== PRINT QUEEN ===============\n";
	// print_board(q);
	// std::cout << "===========================================\n";
	return q;
}

/**
 * @brief               helper function for solve_bf(board b). It validates whether a
 *                      queen-only board has a valid position or not.
 * @param q             queen-only board.
 * @return              whether a queen-only board is valid or not.
 */
static bool validate_queen(board q){
	ll sizex = q[0].size();
	ll sizey = q.size();

	// Board must be square
	if (sizex != sizey) return false;

	// Total number of queens must equal n
	ll total_queens = 0;
	for(ll i = 0; i < sizey; i++)
		for(ll j = 0; j < sizex; j++)
			if(q[i][j] == '#') total_queens++;
	if(total_queens != sizey) return false;

	// Check each row has exactly one queen
	for(ll i = 0; i < sizey; i++){
		ll row_queens = 0;
		for(ll j = 0; j < sizex; j++){
			if(q[i][j] == '#') row_queens++;
		}
		if(row_queens != 1) return false;
	}

	// Check each column has exactly one queen
	for(ll j = 0; j < sizex; j++){
		ll col_queens = 0;
		for(ll i = 0; i < sizey; i++){
			if(q[i][j] == '#') col_queens++;
		}
		if(col_queens != 1) return false;
	}

	// std::cout << "=============== PRINT VALID ===============\n";

	for(ll i = 0; i < sizey; i++){
		for(ll j = 0; j < sizex; j++){
			if(q[i][j] != '#') continue;

			bool horz = true;
			bool vert = true;
			bool corners = true;

			// check horizontal
			for(ll k = 0; k < sizex; k++){
				if(k == j) continue;
				horz &= (q[i][k] == ' ');
			}

			// check vertical
			for(ll k = 0; k < sizey; k++){
				if(k == i) continue;
				vert &= (q[k][j] == ' ');
			}

			// check corners
			if(i-1 >= 0    and j-1 >= 0   ) corners &= (q[i-1][j-1] == ' ');
			if(i-1 >= 0    and j+1 < sizex) corners &= (q[i-1][j+1] == ' ');
			if(i+1 < sizey and j-1 >= 0   ) corners &= (q[i+1][j-1] == ' ');
			if(i+1 < sizey and j+1 < sizex) corners &= (q[i+1][j+1] == ' ');
			
			// std::cout << "############### PRINT INDIV ###############\n";
			// std::cout << "horizontal: " << (horz    ? "TRUE" : "NO") << std::endl;
			// std::cout << "vertical  : " << (vert    ? "TRUE" : "NO") << std::endl;
			// std::cout << "corners   : " << (corners ? "TRUE" : "NO") << std::endl;
			// std::cout << "###########################################\n";
			if(not (horz and vert and corners)) return false;

		}
	}

	// std::cout << "===========================================\n";
	return true;
}

/**
 * @brief               helper function for solve_bf(board b). It produces a board
 *                      of combination of its parameters.
 * @param q             board one.
 * @param b             board two.
 * @return              the combined board.
 */
static board combine_board(board q, board b){
	board new_b = b;
	ll sizex = q[0].size();
	ll sizey = q.size();

	for(ll i = 0; i < sizey; i++){
		for(ll j = 0; j < sizex; j++){
			if(q[i][j] == '#') new_b[i][j] = '#';
		}
	}

	return new_b;
}

board solve_bf(board b){
	// Non-square boards are immediately unsolvable
	if (b.empty() || b.size() != b[0].size()) {
		std::cout << "Board is not square (" << b.size() << "x" << (b.empty() ? 0 : b[0].size()) << "). Unsolvable." << std::endl;
		b.clear();
		return b;
	}

	std::map<char, ll> count = count_color(b);

	// Number of colors must equal n for a valid solution
	ll n = (ll)b.size();
	if ((ll)count.size() != n) {
		std::cout << "Number of colors (" << count.size() << ") != board size (" << n << "). Unsolvable." << std::endl;
		b.clear();
		return b;
	}

	// std::cout << "=============== PRINT COLOR ===============\n";
	// print_map(count);
	// std::cout << "===========================================\n";
	std::map<char, ll> it    = generate_it_map(count);
	// std::cout << "================ PRINT MAP ================\n";
	// print_map(it);
	// std::cout << "===========================================\n";
	

	int i = 0;

	auto start = std::chrono::high_resolution_clock::now(); // start clock

	board res;

	for(; !it.empty(); it = incr_count(count, it)){
		i++;
		board q = generate_queen(b, it);
		if(!(i%1000)){
			board show = combine_board(b, q);
			std::cout << "===========================================\n";
			std::cout << "ITERATION: " << i << std::endl;
			print_board(show);
			std::cout << "===========================================\n";
		}
		if(validate_queen(q)){
			res = q;
			break;
		}
	}

	auto end = std::chrono::high_resolution_clock::now(); // end clock
	std::chrono::duration<double, std::milli> duration = end - start;
	std::cout << "Execution time: " << duration.count() << " ms" << std::endl;
	std::cout << "Number of iterations: " << i << std::endl;

	return res;

	b.clear();
	return b;
}