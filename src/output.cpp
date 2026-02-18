#include "output.h"
#include <fstream>
#include <iostream>
#include <map>
#include <string>


// Map to store color-to-character mappings
static std::map<std::string, char> color_map;
static std::map<char, cv::Vec3b> char_color_map;
static char next_char = 'A';

char color_to_char(int b, int g, int r) {
    // Create a unique string key for the color
    std::string key = std::to_string(b) + "," + 
                      std::to_string(g) + "," + 
                      std::to_string(r);

    // Check if we've seen this color before
    if (!color_map.count(key)) {
        // Assign a new character to this color
        color_map[key] = next_char;
        char_color_map[next_char] = cv::Vec3b(b, g, r);
        next_char++;

        // Wrap: A-Z → a-z → 0-9 → back to A
        if (next_char > 'Z' && next_char < 'a')
            next_char = 'a';
        else if (next_char > 'z')
            next_char = '0';
        else if (next_char > '9' && next_char < 'A')
            next_char = 'A';
    }

    std::cout << "============ PRINT INSIDE TILE ============\n";
    std::cout << b << ' '
              << g << ' '
              << r << std::endl;
    std::cout << color_map[key] << std::endl;
    std::cout << "===========================================\n";

    return color_map[key];
}

static const std::vector<cv::Vec3b> default_colors = {
    cv::Vec3b(80, 180, 255),   cv::Vec3b(80, 255, 80),
    cv::Vec3b(255, 100, 100),  cv::Vec3b(0, 220, 220),
    cv::Vec3b(200, 130, 255),  cv::Vec3b(0, 165, 255),
    cv::Vec3b(128, 128, 255),  cv::Vec3b(255, 255, 0),
    cv::Vec3b(180, 255, 180),  cv::Vec3b(200, 200, 200),
    cv::Vec3b(255, 180, 200),  cv::Vec3b(200, 220, 120),
    cv::Vec3b(140, 200, 255),  cv::Vec3b(210, 160, 210),
    cv::Vec3b(180, 220, 250),  cv::Vec3b(130, 255, 200),
    cv::Vec3b(100, 180, 180),  cv::Vec3b(220, 180, 140),
    cv::Vec3b(160, 160, 220),  cv::Vec3b(200, 255, 200),
};

static int next_default_color_idx = 0;

cv::Vec3b char_to_color(char c) {
    if (char_color_map.find(c) != char_color_map.end()) {
        return char_color_map[c];
    }
    // Generate a color for text-input scenarios where no image was loaded
    cv::Vec3b color = default_colors[next_default_color_idx % default_colors.size()];
    next_default_color_idx++;
    char_color_map[c] = color;
    return color;
}

board read_board_from_image(const std::string &filename, int tile_size) {
    board result;

    // Clear color mappings for new image
    color_map.clear();
    char_color_map.clear();
    next_char = 'A';

    try {
        // Read the image
        cv::Mat image = cv::imread(filename, cv::IMREAD_COLOR);

        if (image.empty()) {
            std::cerr << "Error: Could not read image " << filename << std::endl;
            return result;
        }

        int img_height = image.rows;
        int img_width = image.cols;

        // Calculate number of tiles
        int tiles_y = img_height / tile_size;
        int tiles_x = img_width / tile_size;

        if (tiles_x == 0 || tiles_y == 0) {
            std::cerr << "Error: Tile size too large for image" << std::endl;
            return result;
        }

        // For each tile, get the center region color (average to avoid borders)
        for (int i = 0; i < tiles_y; i++) {
            std::vector<char> row;
            for (int j = 0; j < tiles_x; j++) {
                // Calculate center region of the tile (avoid borders)
                int center_y = i * tile_size + tile_size / 2;
                int center_x = j * tile_size + tile_size / 2;
                
                cv::Vec3b color(image.at<cv::Vec3b>(center_y, center_x));

                std::cout << "============ PRINT COLOR TILES ============\n";
                std::cout << std::to_string(image.at<cv::Vec3b>(center_y, center_x)[0]) << ' '
                          << std::to_string(image.at<cv::Vec3b>(center_y, center_x)[1]) << ' '
                          << std::to_string(image.at<cv::Vec3b>(center_y, center_x)[2]) << std::endl;
                std::cout << "SPLIT!\n";
                std::cout << std::to_string(color[0]) << ' ';
                std::cout << std::to_string(color[1]) << ' ';
                std::cout << std::to_string(color[2]) << '\n';
                std::cout << "===========================================\n";

                // Convert color to character (pass as ints to avoid Vec3b copy issues)
                char tile_char = color_to_char(color[0], color[1], color[2]);
                row.push_back(tile_char);
            }
            result.push_back(row);
        }

        std::cout << "Successfully read board from image: " << tiles_x << "x"
                            << tiles_y << std::endl;

    } catch (const std::exception &e) {
        std::cerr << "Exception reading image: " << e.what() << std::endl;
        result.clear();
    }

    return result;
}

bool write_board_to_image(const std::string &filename, const board &b,
                                                    const board &solution, int tile_size,
                                                    const std::string &queen_img) {
    try {
        if (b.empty() || b[0].empty()) {
            std::cerr << "Error: Empty board" << std::endl;
            return false;
        }

        int tiles_y = b.size();
        int tiles_x = b[0].size();

        // Create output image
        int img_height = tiles_y * tile_size;
        int img_width = tiles_x * tile_size;
        cv::Mat output(img_height, img_width, CV_8UC3);

        // Draw the board with colors
        for (int i = 0; i < tiles_y; i++) {
            for (int j = 0; j < tiles_x; j++) {
                char tile_char = b[i][j];
                cv::Vec3b color = char_to_color(tile_char);

                // Fill the tile with the color
                cv::Rect tile_rect(j * tile_size, i * tile_size, tile_size, tile_size);
                output(tile_rect) = color;

                // Draw border
                cv::rectangle(output, tile_rect, cv::Scalar(0, 0, 0), 1);
            }
        }

        // Load queen image
        cv::Mat queen = cv::imread(queen_img, cv::IMREAD_UNCHANGED);

        if (queen.empty()) {
            std::cerr
                    << "Warning: Could not read queen image, using 'Q' marker instead"
                    << std::endl;

            // Place queens as text markers if image not found
            if (!solution.empty()) {
                for (int i = 0; i < tiles_y && i < (int)solution.size(); i++) {
                    for (int j = 0; j < tiles_x && j < (int)solution[i].size(); j++) {
                        if (solution[i][j] == '#') {
                            int center_y = i * tile_size + tile_size / 2;
                            int center_x = j * tile_size + tile_size / 2;

                            cv::putText(output, "Q", cv::Point(center_x - 15, center_y + 15),
                                                    cv::FONT_HERSHEY_SIMPLEX, 1.5, cv::Scalar(255, 0, 0),
                                                    3);
                        }
                    }
                }
            }
        } else {
            // Resize queen image to fit tile
            int queen_size = (int)(tile_size * 0.8); // 80% of tile size
            cv::Mat queen_resized;
            cv::resize(queen, queen_resized, cv::Size(queen_size, queen_size));

            // Place queens on the board
            if (!solution.empty()) {
                for (int i = 0; i < tiles_y && i < (int)solution.size(); i++) {
                    for (int j = 0; j < tiles_x && j < (int)solution[i].size(); j++) {
                        if (solution[i][j] == '#') {
                            int y_pos = i * tile_size + (tile_size - queen_size) / 2;
                            int x_pos = j * tile_size + (tile_size - queen_size) / 2;

                            // Overlay queen image
                            for (int qy = 0; qy < queen_size; qy++) {
                                for (int qx = 0; qx < queen_size; qx++) {
                                    int out_y = y_pos + qy;
                                    int out_x = x_pos + qx;

                                    if (out_y >= 0 && out_y < img_height && out_x >= 0 &&
                                            out_x < img_width) {

                                        if (queen_resized.channels() == 4) {
                                            // Handle RGBA (with alpha channel)
                                            cv::Vec4b queen_pixel =
                                                    queen_resized.at<cv::Vec4b>(qy, qx);
                                            float alpha = queen_pixel[3] / 255.0f;

                                            if (alpha > 0.1f) { // Only draw if not transparent
                                                cv::Vec3b &out_pixel =
                                                        output.at<cv::Vec3b>(out_y, out_x);
                                                out_pixel[0] = (uchar)(queen_pixel[0] * alpha +
                                                                                             out_pixel[0] * (1 - alpha));
                                                out_pixel[1] = (uchar)(queen_pixel[1] * alpha +
                                                                                             out_pixel[1] * (1 - alpha));
                                                out_pixel[2] = (uchar)(queen_pixel[2] * alpha +
                                                                                             out_pixel[2] * (1 - alpha));
                                            }
                                        } else {
                                            // Handle RGB (no alpha)
                                            cv::Vec3b queen_pixel =
                                                    queen_resized.at<cv::Vec3b>(qy, qx);
                                            // Simple threshold for transparency (assuming white
                                            // background)
                                            if (queen_pixel[0] < 250 || queen_pixel[1] < 250 ||
                                                    queen_pixel[2] < 250) {
                                                output.at<cv::Vec3b>(out_y, out_x) = queen_pixel;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        // Save the output image
        bool success = cv::imwrite(filename, output);

        if (success) {
            std::cout << "Successfully wrote board to image: " << filename
                                << std::endl;
        } else {
            std::cerr << "Error: Could not write image " << filename << std::endl;
        }

        return success;

    } catch (const std::exception &e) {
        std::cerr << "Exception writing image: " << e.what() << std::endl;
        return false;
    }
}

bool write_board_to_text(const std::string &filename, const board &b) {
    try {
        std::ofstream outfile(filename);

        if (!outfile.is_open()) {
            std::cerr << "Error: Could not open file " << filename << " for writing"
                                << std::endl;
            return false;
        }

        for (const auto &row : b) {
            for (char c : row) {
                outfile << c;
            }
            outfile << '\n';
        }

        outfile.close();
        std::cout << "Successfully wrote board to text file: " << filename
                            << std::endl;
        return true;

    } catch (const std::exception &e) {
        std::cerr << "Exception writing text file: " << e.what() << std::endl;
        return false;
    }
}
