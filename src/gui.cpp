// Windows file dialog - include before ImGui to avoid conflicts
#ifdef _WIN32
#define GLFW_EXPOSE_NATIVE_WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <commdlg.h>
#endif

#include "gui.h"
#include "input.h"
#include "bf_queen.h"
#include "output.h"
#include "bf_queen_gui.h"
#include <opencv2/opencv.hpp>
#include "../imgui/imgui.h"
#include "../imgui/backends/imgui_impl_glfw.h"
#include "../imgui/backends/imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>

#ifdef _WIN32
#include <GLFW/glfw3native.h>
#endif

#include <thread>
#include <atomic>
#include <mutex>
#include <iostream>

// Helper function to combine boards
static board combine_board(const board &q, const board &b) {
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

// Windows file dialog helper functions
#ifdef _WIN32
static bool open_file_dialog(GLFWwindow* window, char* buffer, size_t buffer_size, 
                             const char* filter, const char* title) {
    OPENFILENAMEA ofn;
    char file_path[MAX_PATH] = "";
    
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = glfwGetWin32Window(window);
    ofn.lpstrFile = file_path;
    ofn.nMaxFile = sizeof(file_path);
    ofn.lpstrFilter = filter;
    ofn.nFilterIndex = 1;
    ofn.lpstrFileTitle = NULL;
    ofn.nMaxFileTitle = 0;
    ofn.lpstrInitialDir = NULL;
    ofn.lpstrTitle = title;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;
    
    if (GetOpenFileNameA(&ofn) == TRUE) {
        strncpy(buffer, file_path, buffer_size - 1);
        buffer[buffer_size - 1] = '\0';
        return true;
    }
    return false;
}

static bool save_file_dialog(GLFWwindow* window, char* buffer, size_t buffer_size,
                             const char* filter, const char* title) {
    OPENFILENAMEA ofn;
    char file_path[MAX_PATH] = "";
    
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = glfwGetWin32Window(window);
    ofn.lpstrFile = file_path;
    ofn.nMaxFile = sizeof(file_path);
    ofn.lpstrFilter = filter;
    ofn.nFilterIndex = 1;
    ofn.lpstrFileTitle = NULL;
    ofn.nMaxFileTitle = 0;
    ofn.lpstrInitialDir = NULL;
    ofn.lpstrTitle = title;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT | OFN_NOCHANGEDIR;
    
    if (GetSaveFileNameA(&ofn) == TRUE) {
        strncpy(buffer, file_path, buffer_size - 1);
        buffer[buffer_size - 1] = '\0';
        return true;
    }
    return false;
}
#endif

// Global state for thread synchronization
static std::atomic<bool> solving_thread_active(false);
static std::mutex state_mutex;

void solve_with_gui(
    GUIState &state,
    std::function<void(int, const board &, const board &)> progress_cb) {
  state.solving = true;
  state.solved = false;
  state.has_solution = false;
  state.status_message = "Solving...";
  state.current_iteration = 0;

  // Read input board
  board input_board;
  if (state.is_image_input) {
    // Compute tile_size from tile_count: load image to get dimensions
    cv::Mat img = cv::imread(state.input_file);
    if (img.empty()) {
      state.status_message = "Error: Could not read input image!";
      state.solving = false;
      return;
    }
    int tile_size = img.cols / state.tile_count;
    if (tile_size <= 0) {
      state.status_message = "Error: Tile count too large for image!";
      state.solving = false;
      return;
    }
    input_board = read_board_from_image(state.input_file, tile_size);
  } else {
    input_board = get_board(state.input_file);
  }

  if (input_board.empty()) {
    state.status_message = "Error: Could not read input file!";
    state.solving = false;
    return;
  }

  state.original_board = input_board;

  // Solve with progress callback
  board solution =
      solve_bf_with_progress(input_board, state.print_interval, progress_cb,
                             &state.total_iterations, &state.execution_time_ms);

  state.solution_board = solution;
  state.has_solution = !solution.empty();
  state.solving = false;
  state.solved = true;

  if (state.has_solution) {
    state.status_message = "Solution found!";

    // Write outputs
    board combined = combine_board(solution, input_board);

    // Write text output
    if (strlen(state.output_text_file) > 0) {
      write_board_to_text(state.output_text_file, combined);
    }

    // Write image output - use a default tile size of 50 for text-to-image, or computed from tile_count
    if (strlen(state.output_image_file) > 0) {
      int output_tile_size = 50;
      if (state.is_image_input) {
        cv::Mat img = cv::imread(state.input_file);
        if (!img.empty()) output_tile_size = img.cols / state.tile_count;
      }
      write_board_to_image(state.output_image_file, input_board, solution,
                           output_tile_size, state.queen_image_file);
    }
  } else {
    state.status_message = "No solution found!";
  }
}

static void glfw_error_callback(int error, const char *description) {
  std::cerr << "GLFW Error " << error << ": " << description << std::endl;
}

int run_gui() {
  // Setup window
  glfwSetErrorCallback(glfw_error_callback);
  if (!glfwInit())
    return 1;

  // GL 3.0 + GLSL 130
  const char *glsl_version = "#version 130";
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);

  // Create window
  GLFWwindow *window =
      glfwCreateWindow(1280, 720, "Queen Solver - Brute Force", NULL, NULL);
  if (window == NULL)
    return 1;

  glfwMakeContextCurrent(window);
  glfwSwapInterval(1); // Enable vsync

  // Setup Dear ImGui context
  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGuiIO &io = ImGui::GetIO();
  (void)io;
  io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

  // Setup Dear ImGui style
  ImGui::StyleColorsDark();

  // Setup Platform/Renderer backends
  ImGui_ImplGlfw_InitForOpenGL(window, true);
  ImGui_ImplOpenGL3_Init(glsl_version);

  // GUI State
  GUIState state;

  // Main loop
  while (!glfwWindowShouldClose(window)) {
    glfwPollEvents();

    // Start the Dear ImGui frame
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    // Main window
    {
      ImGui::SetNextWindowPos(ImVec2(0, 0));
      ImGui::SetNextWindowSize(ImVec2(io.DisplaySize.x, io.DisplaySize.y));
      ImGui::Begin("Queen Solver", NULL,
                   ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
                       ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_MenuBar);

      // Menu Bar
      if (ImGui::BeginMenuBar()) {
        if (ImGui::BeginMenu("File")) {
          if (ImGui::MenuItem("Exit")) {
            glfwSetWindowShouldClose(window, true);
          }
          ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Help")) {
          if (ImGui::MenuItem("About")) {
            ImGui::OpenPopup("About");
          }
          ImGui::EndMenu();
        }
        ImGui::EndMenuBar();
      }

      // About popup
      if (ImGui::BeginPopupModal("About", NULL,
                                 ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::Text("Queen Solver - Brute Force Algorithm");
        ImGui::Text("Solves the LinkedIn Queen Game puzzle");
        ImGui::Separator();
        ImGui::Text("Version 1.0");
        if (ImGui::Button("Close")) {
          ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
      }

      ImGui::Separator();
      ImGui::Text("Input Settings");
      ImGui::Separator();

      // Input type selector
      ImGui::RadioButton("Text File Input", &state.is_image_input, 0);
      ImGui::SameLine();
      ImGui::RadioButton("Image File Input", &state.is_image_input, 1);

      // Input file
      ImGui::InputText("Input File", state.input_file,
                       sizeof(state.input_file));
      ImGui::SameLine();
      if (ImGui::Button("Browse##input")) {
        #ifdef _WIN32
        const char* filter;
        if (state.is_image_input) {
            filter = "Image Files\0*.png;*.jpg;*.jpeg;*.bmp\0All Files\0*.*\0";
        } else {
            filter = "Text Files\0*.txt\0All Files\0*.*\0";
        }
        open_file_dialog(window, state.input_file, sizeof(state.input_file), 
                       filter, "Select Input File");
        #endif
      }

      // Tile count (only for image input)
      if (state.is_image_input) {
        ImGui::SliderInt("Board Size (n x n)", &state.tile_count, 2, 20);
        ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f),
                           "Number of tiles per row/column in the input image");
      }

      ImGui::Separator();
      ImGui::Text("Output Settings");
      ImGui::Separator();

      // Output text file
      ImGui::InputText("Output Text File", state.output_text_file,
                       sizeof(state.output_text_file));
      ImGui::SameLine();
      if (ImGui::Button("Browse##output_text")) {
        #ifdef _WIN32
        save_file_dialog(window, state.output_text_file, sizeof(state.output_text_file),
                       "Text Files\0*.txt\0All Files\0*.*\0", "Save Text Output");
        #endif
      }

      // Output image file
      ImGui::InputText("Output Image File", state.output_image_file,
                       sizeof(state.output_image_file));
      ImGui::SameLine();
      if (ImGui::Button("Browse##output_image")) {
        #ifdef _WIN32
        save_file_dialog(window, state.output_image_file, sizeof(state.output_image_file),
                       "Image Files\0*.png;*.jpg;*.jpeg;*.bmp\0All Files\0*.*\0", "Save Image Output");
        #endif
      }

      // Queen image file
      ImGui::InputText("Queen Image", state.queen_image_file,
                       sizeof(state.queen_image_file));
      ImGui::SameLine();
      if (ImGui::Button("Browse##queen")) {
        #ifdef _WIN32
        open_file_dialog(window, state.queen_image_file, sizeof(state.queen_image_file),
                       "Image Files\0*.png;*.jpg;*.jpeg;*.bmp;*.webp\0All Files\0*.*\0", "Select Queen Image");
        #endif
      };

      ImGui::Separator();
      ImGui::Text("Solver Settings");
      ImGui::Separator();

      // Print interval
      ImGui::SliderInt("Progress Update Interval", &state.print_interval, 100,
                       10000);
      ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f),
                         "Update display every N iterations");

      ImGui::Separator();

      // Solve button
      bool can_solve = !state.solving && strlen(state.input_file) > 0;
      if (!can_solve) {
        ImGui::BeginDisabled();
      }

      if (ImGui::Button("Solve", ImVec2(200, 40))) {
        // Launch solving in separate thread
        solving_thread_active = true;
        std::thread solve_thread([&state]() {
          auto progress_callback = [&state](int iteration, const board &orig,
                                            const board &attempt) {
            std::lock_guard<std::mutex> lock(state_mutex);
            state.current_iteration = iteration;
            state.current_attempt = attempt;
            state.show_progress = true;
          };

          solve_with_gui(state, progress_callback);
          solving_thread_active = false;
        });
        solve_thread.detach();
      }

      if (!can_solve) {
        ImGui::EndDisabled();
      }

      ImGui::SameLine();

      // Status
      ImGui::Text("Status: %s", state.status_message.c_str());

      // Progress indicator
      if (state.solving) {
        ImGui::Separator();
        if (state.total_iterations > 0) {
          ImGui::Text("Solving... Iteration: %d / %lld", state.current_iteration, state.total_iterations);
          float pct = (float)state.current_iteration / (float)state.total_iterations;
          ImGui::ProgressBar(pct, ImVec2(-1, 0));
        } else {
          ImGui::Text("Solving... Iteration: %d", state.current_iteration);
          ImGui::ProgressBar(-1.0f * ImGui::GetTime(), ImVec2(-1, 0));
        }
      }

      // Execution time display
      if (state.solved && state.execution_time_ms > 0) {
        if (state.execution_time_ms >= 1000.0) {
          ImGui::Text("Execution Time: %.2f seconds", state.execution_time_ms / 1000.0);
        } else {
          ImGui::Text("Execution Time: %.2f ms", state.execution_time_ms);
        }
      }

      // Show current progress board
      if (state.show_progress && !state.current_attempt.empty()) {
        ImGui::Separator();
        ImGui::Text("Current Attempt (Iteration %d):", state.current_iteration);

        ImGui::BeginChild("BoardPreview", ImVec2(0, 300), true);

        std::lock_guard<std::mutex> lock(state_mutex);
        for (const auto &row : state.current_attempt) {
          std::string row_str;
          for (char c : row) {
            row_str += c;
            row_str += ' ';
          }
          ImGui::TextUnformatted(row_str.c_str());
        }

        ImGui::EndChild();
      }

      // Show solution
      if (state.solved && state.has_solution && !state.solution_board.empty()) {
        ImGui::Separator();
        ImGui::Text("Solution Found!");

        ImGui::BeginChild("SolutionPreview", ImVec2(0, 300), true);

        board combined =
            combine_board(state.solution_board, state.original_board);
        for (const auto &row : combined) {
          std::string row_str;
          for (char c : row) {
            row_str += c;
            row_str += ' ';
          }
          ImGui::TextUnformatted(row_str.c_str());
        }

        ImGui::EndChild();
      }

      ImGui::End();
    }

    // Rendering
    ImGui::Render();
    int display_w, display_h;
    glfwGetFramebufferSize(window, &display_w, &display_h);
    glViewport(0, 0, display_w, display_h);
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    glfwSwapBuffers(window);
  }

  // Cleanup
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();

  glfwDestroyWindow(window);
  glfwTerminate();

  return 0;
}
