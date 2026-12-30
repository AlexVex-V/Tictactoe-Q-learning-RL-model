#include "raylib.h"
#include "RLmodel.hpp"
#include <vector>
#include <iostream>

typedef enum programme_screen { TRAIN, TRAINING, MENU, EXPLORE, PICK_PLAYER, GAME } programme_screen;
typedef enum square_status { EMPTY, CROSS, CIRCLE } square_status;

typedef struct selection_square {
    Vector2 position;
    Vector2 size;
    Rectangle bounds() const {
        return (Rectangle){position.x, position.y, size.x, size.y};
    }

    square_status status;
    Color square_color;
    Color square_color_selected;
    Color Xcolor;
    Color Ocolor;
} selection_square;

typedef struct menu_button {
    Vector2 position;
    Vector2 size;
    Rectangle bounds() const {
        return (Rectangle){position.x, position.y, size.x, size.y};
    }
    const char* text;
    int font_size;
    Vector2 text_position() const {
        Vector2 pos{ position };
        pos.x += size.x / 2;
        pos.y += size.y / 2;
        return pos;
    }
    Color box_color;
    Color text_color;
} menu_button;

typedef struct insertion_box {
    Vector2 position;
    Vector2 size;
    Rectangle bounds() const {
        return (Rectangle){position.x, position.y, size.x, size.y};
    }
    const char* text;
    int font_size_text;
    Vector2 text_position() const {
        Vector2 pos{ position };
        pos.x += size.x / 2;
        pos.y += size.y / 2;
        return pos;
    }
    const char* title;
    int font_size_title;
    Vector2 title_position() const {
        Vector2 pos{ position };
        pos.y -= font_size_title + 5;
        return pos;
    }
    Color box_color;
    Color selected_color;
    Color edge_color;
    Color text_color;
    Color title_color;
    bool selected;
} insertion_box;

void DrawCircleOnSquare(selection_square square, float thick) {
    // DrawCircleLines(square.position.x + square.size.x/2, square.position.y + square.size.y/2, static_cast<float>(square.size.x / 2 - 10), square.Ocolor);
    DrawCircle(square.position.x + square.size.x/2, square.position.y + square.size.y/2, static_cast<float>(square.size.x / 2 - 10), square.Ocolor);
    DrawCircle(square.position.x + square.size.x/2, square.position.y + square.size.y/2, static_cast<float>(square.size.x / 2 - 10) - thick, square.square_color);
}

void DrawCrossOnSquare(selection_square square, int offset, float thick) {
    DrawLineEx((Vector2){ square.position.x + offset, square.position.y + offset}, (Vector2){ square.position.x + square.size.x - offset, square.position.y + square.size.y - offset }, thick, square.Xcolor);
    DrawLineEx((Vector2){ square.position.x + square.size.x - offset, square.position.y + offset }, (Vector2){ square.position.x + offset, square.position.y + square.size.y - offset }, thick, square.Xcolor);
}

void DrawSelectionSquare(selection_square square) {
    if (CheckCollisionPointRec(GetMousePosition(), square.bounds()) && square.status == EMPTY) {
        DrawRectangle(square.position.x, square.position.y, square.size.x, square.size.y, square.square_color_selected);
    } else {
        DrawRectangle(square.position.x, square.position.y, square.size.x, square.size.y, square.square_color);
    }
}

void DrawTextCentered(const char* text, int cx, int cy, int fontSize, Color color) {
    int width = MeasureText(text, fontSize);
    DrawText(text, cx - width / 2, cy - fontSize / 2, fontSize, color);
}

void DrawMenuButton(menu_button menu) {
    DrawRectangle(menu.position.x, menu.position.y, menu.size.x, menu.size.y, menu.box_color);
    DrawTextCentered(menu.text, menu.text_position().x, menu.text_position().y, menu.font_size, menu.text_color);
}

void DrawInsertionBox(insertion_box insert) {
    if (insert.selected == true) {
        insert.box_color = ORANGE;
    } else {
        insert.box_color = WHITE;
    }
    DrawRectangle(insert.position.x, insert.position.y, insert.size.x, insert.size.y, insert.box_color);
    DrawRectangleLinesEx(insert.bounds(), 2.5, insert.edge_color);
    DrawText(insert.title, insert.title_position().x, insert.title_position().y, insert.font_size_title, insert.title_color);
    DrawTextCentered(insert.text, insert.text_position().x, insert.text_position().y, insert.font_size_text, insert.text_color);
}

int main() {
    int scalar{ 100 };
    int window_width{ 16 * scalar };
    int window_height{ 9 * scalar };

    SetTargetFPS(60);

    InitWindow(window_width, window_height, "RL model for tic-tac-toe");

    // Initialize menu buttons
    menu_button play_button{ 0 };
    menu_button explore_button{ 0 };
    menu_button train_model_button{ 0 };
    menu_button pick_player_1_button{ 0 };
    menu_button pick_player_2_button{ 0 };

    play_button.size = (Vector2){ 1000, 100 };
    play_button.position = (Vector2){ window_width / 2.0f - (play_button.size.x)/2.0f, window_height / 2.0f - (play_button.size.y)/2 };
    play_button.text = "PLAY MODEL";
    play_button.font_size = 80;
    play_button.box_color = LIGHTGRAY;
    play_button.text_color = BLACK;

    explore_button.size = (Vector2){ 1000, 100 };
    explore_button.position = (Vector2){ window_width / 2.0f - (explore_button.size.x)/2.0f, window_height / 2.0f + 70 };
    explore_button.text = "EXPLORE Q-TABLE";
    explore_button.font_size = 80;
    explore_button.box_color = LIGHTGRAY;
    explore_button.text_color = BLACK;

    train_model_button.size = (Vector2){ 800, 100 };
    train_model_button.position = (Vector2){ window_width / 2.0f - 550, window_height / 2.0f + 250 };
    train_model_button.text = "TRAIN MODEL";
    train_model_button.font_size = 80;
    train_model_button.box_color = LIGHTGRAY;
    train_model_button.text_color = BLACK;

    pick_player_1_button.size = (Vector2){ 1000, 100 };
    pick_player_1_button.position = (Vector2){ window_width / 2.0f - (pick_player_1_button.size.x)/2.0f, window_height / 2.0f - (pick_player_1_button.size.y)/2.0f - 10 };
    pick_player_1_button.text = "PLAYER 1";
    pick_player_1_button.font_size = 80;
    pick_player_1_button.box_color = LIGHTGRAY;
    pick_player_1_button.text_color = BLACK;

    pick_player_2_button.size = (Vector2){ 1000, 100 };
    pick_player_2_button.position = (Vector2){ window_width / 2.0f - (pick_player_1_button.size.x)/2.0f, window_height / 2.0f + (pick_player_1_button.size.y)/2.0f + 10 };
    pick_player_2_button.text = "PLAYER 2";
    pick_player_2_button.font_size = 80;
    pick_player_2_button.box_color = LIGHTGRAY;
    pick_player_2_button.text_color = BLACK;

    insertion_box insert_iterations{ 0 };
    insertion_box insert_learning_rate{ 0 };
    insertion_box insert_discount_factor{ 0 };

    int iterations{};
    double learning_rate{ 0 };
    double discount_factor{ 0 };

    bool iterations_is_inputted = false;
    bool learning_rate_is_inputted = false;
    bool discount_factor_is_inputted = false;

    bool model_trained = false;

    // MAAK FUNCTION VAN
    insert_iterations.size = (Vector2){ 1100, 70 };
    insert_iterations.position = (Vector2){ window_width / 2.0f - (insert_iterations.size.x)/2.0f, window_height / 2.0f - 130};
    insert_iterations.title = "Insert amount of iterations as positive integer < 9999999";
    insert_iterations.font_size_title = 30;
    insert_iterations.title_color = BLACK;
    insert_iterations.text_color = BLACK;
    insert_iterations.edge_color = BLACK;
    insert_iterations.selected = false;
    insert_iterations.font_size_text = 40;

    insert_learning_rate.size = (Vector2){ 1100, 70 };
    insert_learning_rate.position = (Vector2){ window_width / 2.0f - (insert_learning_rate.size.x)/2.0f, window_height / 2.0f};
    insert_learning_rate.title = "Insert learning rate as a positive double between 0 and 1 (recommended: 0.5)";
    insert_learning_rate.font_size_title = 30;
    insert_learning_rate.title_color = BLACK;
    insert_learning_rate.text_color = BLACK;
    insert_learning_rate.edge_color = BLACK;
    insert_learning_rate.selected = false;
    insert_learning_rate.font_size_text = 40;

    insert_discount_factor.size = (Vector2){ 1100, 70 };
    insert_discount_factor.position = (Vector2){ window_width / 2.0f - (insert_discount_factor.size.x)/2.0f, window_height / 2.0f + 130};
    insert_discount_factor.title = "Insert discount factor as a positive double between 0 and 1 (recommended: 0.95)";
    insert_discount_factor.font_size_title = 30;
    insert_discount_factor.title_color = BLACK;
    insert_discount_factor.text_color = BLACK;
    insert_discount_factor.edge_color = BLACK;
    insert_discount_factor.selected = false;
    insert_discount_factor.font_size_text = 40;

    std::string input_iterations;
    std::string input_learning_rate;
    std::string input_discount_factor;

    std::vector<selection_square> grid(9);
    std::vector<int> board(9, 0);
    RLmodel model;
    int player{ 1 };
    int user_player;
    int model_player;
    bool game_end{ false };

    for (int i{ 0 }; i < 3; i++) {
        for (int j{ 0 }; j < 3; j++) {
            grid[j + i*3].size = (Vector2){ 200, 200 };
            grid[j + i*3].position = (Vector2){
                window_width / 2 - (grid[j + i*3].size.x)/2 + (grid[j + i*3].size.x + 20) * (j - 1),
                window_height/2 - (grid[j + i*3].size.y)/2 + (grid[j + i*3].size.y + 20) * (i - 1)};
            grid[j + i*3].status = EMPTY;
            grid[j + i*3].square_color = RAYWHITE;
            grid[j + i*3].square_color_selected = ORANGE;
            grid[j + i*3].Xcolor = BLUE;
            grid[j + i*3].Ocolor = RED;
        }
    }

    programme_screen screen = TRAIN;

    while (!WindowShouldClose()) {
        // window management

        switch (screen)
        {
            case TRAIN:
            {
                // FUNCTION VAN MAKEN
                // Event checking for insertions
                if (CheckCollisionPointRec(GetMousePosition(), insert_iterations.bounds()) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    if (!insert_iterations.selected) {
                        insert_iterations.selected = true;
                        insert_learning_rate.selected = false;
                        insert_discount_factor.selected = false;
                    } else {
                        insert_iterations.selected = false;
                    }
                }

                if (insert_iterations.selected) {
                    int num{};
                    while((num = GetCharPressed()) > 0) {
                        if (num >= '0' && num <= '9' && input_iterations.size() < 8) {
                            input_iterations += static_cast<char>(num);
                            insert_iterations.text = input_iterations.c_str();
                        }
                    }

                    if (IsKeyPressed(KEY_BACKSPACE) && !input_iterations.empty()) {
                        input_iterations.pop_back();
                    }

                    if (IsKeyPressed(KEY_ENTER) && !input_iterations.empty()) {
                        iterations = std::stoi(input_iterations);
                        iterations_is_inputted = true;
                        insert_iterations.selected = false;
                    }
                }

                // Event checking for learning rate.
                if (CheckCollisionPointRec(GetMousePosition(), insert_learning_rate.bounds()) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    if (!insert_learning_rate.selected) {
                        insert_learning_rate.selected = true;
                        insert_iterations.selected = false;
                        insert_discount_factor.selected = false;
                    } else {
                        insert_learning_rate.selected = false;
                    }
                }

                if (insert_learning_rate.selected) {
                    int num{};
                    while((num = GetCharPressed()) > 0) {
                        if ((num == '.' || (num >= '0' && num <= '9')) && input_learning_rate.size() < 8) {
                            input_learning_rate += static_cast<char>(num);
                            insert_learning_rate.text = input_learning_rate.c_str();
                        }
                    }

                    if (IsKeyPressed(KEY_BACKSPACE) && !input_learning_rate.empty()) {
                        input_learning_rate.pop_back();
                    }

                    if (IsKeyPressed(KEY_ENTER) && !input_learning_rate.empty()) {
                        learning_rate = std::stod(input_learning_rate);
                        learning_rate_is_inputted = true;
                        insert_learning_rate.selected = false;
                    }
                }

                // Event checking for discount factor.
                if (CheckCollisionPointRec(GetMousePosition(), insert_discount_factor.bounds()) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    if (!insert_discount_factor.selected) {
                        insert_discount_factor.selected = true;
                        insert_iterations.selected = false;
                        insert_learning_rate.selected = false;
                    } else {
                        insert_discount_factor.selected = false;
                    }
                }

                if (insert_discount_factor.selected) {
                    int num{};
                    while((num = GetCharPressed()) > 0) {
                        if ((num == '.' || (num >= '0' && num <= '9')) && input_discount_factor.size() < 8) {
                            input_discount_factor += static_cast<char>(num);
                            insert_discount_factor.text = input_discount_factor.c_str();
                        }
                    }

                    if (IsKeyPressed(KEY_BACKSPACE) && !input_discount_factor.empty()) {
                        input_discount_factor.pop_back();
                    }

                    if (IsKeyPressed(KEY_ENTER) && !input_discount_factor.empty()) {
                        discount_factor = std::stod(input_discount_factor);
                        discount_factor_is_inputted = true;
                        insert_discount_factor.selected = false;
                    }
                }

                if (CheckCollisionPointRec(GetMousePosition(), train_model_button.bounds())) {
                    train_model_button.box_color = ORANGE;
                } else {
                    train_model_button.box_color = LIGHTGRAY;
                }

                if (
                    CheckCollisionPointRec(GetMousePosition(), train_model_button.bounds()) && 
                    IsMouseButtonDown(MOUSE_BUTTON_LEFT) &&
                    discount_factor_is_inputted == true &&
                    iterations_is_inputted == true &&
                    learning_rate_is_inputted == true) {
                    screen = TRAINING;
                }

            } break;
            case TRAINING:
            {
                if (model_trained == false) {
                    model.train(iterations, learning_rate, discount_factor, 0.05);
                    model_trained = true;
                }
                if (model_trained == true && IsKeyDown(KEY_ENTER)) {
                    screen = MENU;
                }
            } break;
            case MENU:
            {
                if (CheckCollisionPointRec(GetMousePosition(), play_button.bounds())) {
                    play_button.box_color = ORANGE;
                } else {
                    play_button.box_color = LIGHTGRAY;
                }

                if (CheckCollisionPointRec(GetMousePosition(), play_button.bounds()) && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                    screen = PICK_PLAYER;
                }

                if (CheckCollisionPointRec(GetMousePosition(), explore_button.bounds())) {
                    explore_button.box_color = ORANGE;
                } else {
                    explore_button.box_color = LIGHTGRAY;
                }

                if (CheckCollisionPointRec(GetMousePosition(), explore_button.bounds()) && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                    screen = EXPLORE;
                }
            } break;
            case PICK_PLAYER:
            {
                if (CheckCollisionPointRec(GetMousePosition(), pick_player_1_button.bounds())) {
                    pick_player_1_button.box_color = ORANGE;
                } else {
                    pick_player_1_button.box_color = LIGHTGRAY;
                }
                if (CheckCollisionPointRec(GetMousePosition(), pick_player_2_button.bounds())) {
                    pick_player_2_button.box_color = ORANGE;
                } else {
                    pick_player_2_button.box_color = LIGHTGRAY;
                }
                if (CheckCollisionPointRec(GetMousePosition(), pick_player_1_button.bounds()) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    user_player = 1;
                    model_player = 2;
                    screen = GAME;
                }
                if (CheckCollisionPointRec(GetMousePosition(), pick_player_2_button.bounds()) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    user_player = 2;
                    model_player = 1;
                    screen = GAME;
                }
            } break;
            case EXPLORE:
            {

            } break;
            case GAME:
            {
                if (game_end == false) {
                    if (player == model_player) {
                        int state_index = generate_state_index(board);
                        int action = model.pick_greedy(state_index);
                        if (model_player == 1) {
                            grid[action].status = CROSS;
                            if (status_check(generate_state_index(board), action, model_player)) {
                                game_end = true;
                            }
                            board[action] = 1;
                            player = switch_player(player);
                        } else {
                            grid[action].status = CIRCLE;
                            if (status_check(generate_state_index(board), action, model_player)) {
                                game_end = true;
                            }
                            board[action] = 2;
                            player = switch_player(player);
                        }
                    } else {
                        for (int i{ 0 }; i < 9; i++) {
                            if (CheckCollisionPointRec(GetMousePosition(), grid[i].bounds()) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                                if (check_legal(generate_state_index(board), i)) {
                                    if (user_player == 1) {
                                        grid[i].status = CROSS;
                                        if (status_check(generate_state_index(board), i, user_player)) {
                                            game_end = true;
                                        }
                                        board[i] = 1;
                                        player = switch_player(player);
                                    } else {
                                        grid[i].status = CIRCLE;
                                        if (status_check(generate_state_index(board), i, user_player)) {
                                            game_end = true;
                                        }
                                        board[i] = 2;
                                        player = switch_player(player);
                                    }
                                }
                            }
                        }
                    }
                }

            } break;
        }

        // Draw
        BeginDrawing();
            ClearBackground(WHITE);

            switch(screen)
            {
                case TRAIN:
                {
                    DrawText("PLEASE FILL IN HYPERPARAMETERS",insert_iterations.position.x, insert_iterations.title_position().y - 160, 50, BLACK);
                    DrawText("PRESS ENTER TO CONFIRM EACH VALUE",insert_iterations.position.x, insert_iterations.title_position().y - 80, 50, BLACK);
                    // Draw insertion box for amount of insertions.
                    DrawInsertionBox(insert_iterations);
                    DrawInsertionBox(insert_learning_rate);
                    DrawInsertionBox(insert_discount_factor);

                    DrawMenuButton(train_model_button);


                } break;
                case TRAINING:
                {
                    if (model_trained == false) {
                        DrawTextCentered("TRAINING MODEL...", window_width / 2, window_height / 2, 80, BLACK);
                    } else {
                        DrawTextCentered("MODEL TRAINING COMPLETE", window_width / 2, window_height / 2 - 45, 80, BLACK);
                        DrawTextCentered("PRESS ENTER TO CONTINUE", window_width / 2, window_height / 2 + 45, 80, BLACK);
                    }
                } break;
                case MENU:
                {
                    // Draw menu buttons
                    DrawMenuButton(play_button);
                    DrawMenuButton(explore_button);
                } break;
                case PICK_PLAYER:
                {
                    DrawText("PICK PLAYER", pick_player_1_button.position.x, pick_player_1_button.position.y - pick_player_1_button.size.y - 10, 80, BLACK);
                    DrawMenuButton(pick_player_1_button);
                    DrawMenuButton(pick_player_2_button);
                } break;
                case GAME:
                {
                    for (int i{ 0 }; i < 9; i++) {
                        DrawSelectionSquare(grid[i]);
                        if (grid[i].status == CROSS) {
                            DrawCrossOnSquare(grid[i], 20, 8.0f);
                        } else if (grid[i].status == CIRCLE) {
                            DrawCircleOnSquare(grid[i], 8.0f);
                        }
                    }

                    if (game_end == true) {
                        DrawTextCentered("GAME END", window_width / 2, window_height / 2, 80, BLACK);
                    }
                } break;
                case EXPLORE:
                {

                } break;
            }
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
