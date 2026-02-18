#ifndef OUTPUT_H
#define OUTPUT_H

#include <opencv2/opencv.hpp>
#include <string>
#include "input.h"

/**
 * @brief               Read board from image file
 * @param filename      Path to image file
 * @param tile_size     Size of each tile in pixels (n x n)
 * @return              Board represented as char grid, empty if error
 */
board read_board_from_image(const std::string& filename, int tile_size);

/**
 * @brief               Write board with queens to image file
 * @param filename      Output image file path
 * @param b             Original board
 * @param solution      Solution board with queen positions
 * @param tile_size     Size of each tile in pixels (n x n)
 * @param queen_img     Path to queen image file
 * @return              True if successful, false otherwise
 */
bool write_board_to_image(const std::string& filename, const board& b, 
                          const board& solution, int tile_size, 
                          const std::string& queen_img);

/**
 * @brief               Convert RGB color to character representation
 * @param b             Blue channel (0-255)
 * @param g             Green channel (0-255)
 * @param r             Red channel (0-255)
 * @return              Character representing the color
 */
char color_to_char(int b, int g, int r);

/**
 * @brief               Convert character to RGB color
 * @param c             Character representing the color
 * @return              OpenCV Vec3b color (BGR)
 */
cv::Vec3b char_to_color(char c);

/**
 * @brief               Write board to text file
 * @param filename      Output text file path
 * @param b             Board to write
 * @return              True if successful, false otherwise
 */
bool write_board_to_text(const std::string& filename, const board& b);

#endif
