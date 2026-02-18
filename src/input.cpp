#include "input.h"

std::tuple<bool, ll, ll> verify_board(board& raw_input){
	if(raw_input.empty()) return std::make_tuple(false, -1ll, -1ll);

	ll sizex = raw_input[0].size();
	ll sizey = raw_input.size();

	for(auto& it : raw_input){
		if(sizex != it.size()) return std::make_tuple(false, -1ll, -1ll);
	}

	return std::make_tuple(true, sizex, sizey);
}


board get_board(std::string file_name){
	board raw_input;
	std::string buff; // buffer for each input lines

	try{
		std::fstream input_file(file_name); // open file

		while(std::getline(input_file, buff)){ // transfer character from buffer to board
			std::vector<char> row;
			for(char& c : buff){
				row.push_back(c);
			}
			raw_input.push_back(row);
		}

		// verification
		std::tuple is_valid = verify_board(raw_input);
		if(!std::get<0>(is_valid)){
			raw_input.clear();
			input_file.close();
			return raw_input;
		}

		input_file.close();
		return raw_input;
	}catch(...){
		raw_input.clear();
		return raw_input;
	}
}