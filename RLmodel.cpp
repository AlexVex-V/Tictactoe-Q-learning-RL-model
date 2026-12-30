#include <iostream>
#include <vector>
#include <random>
#include "RLmodel.hpp"

// static void print_board(const std::vector<int>& board) {
//     for (int i{ 0 }; i < board.size(); i++) {
//         if (i % 3 == 0 && i != 0) {
//             std::cout << '\n';
//         }
//         std::cout << board[i] << ' ';
//     }
//     std::cout << std::endl;
// }


static int int_pow(int integer, int exponent) {
    if (exponent < 0) {
        std::cout << "Negative exponent inserted" << std::endl;
        exit(EXIT_FAILURE);
    } else if (exponent == 0) {
        return 1;
    }

    int product{ 1 };
    for (int i{ 0 }; i < exponent; i++) {
        product *= integer;
    }

    return product;
}

static double rand_01() {
    // acts as seed, change as you wish.
    static std::mt19937_64 rand(1);
    static std::uniform_real_distribution<double> distribution(0.0, 1.0);
    return distribution(rand);
}

static int rand_int(int upperbound) {
    static std::mt19937_64 rand(1);
    static std::uniform_int_distribution<int> distribution(0, upperbound);
    return distribution(rand);
}

// Reward function

// state action pairs

static std::vector<int> generate_board(int state) {
    std::vector<int> board(9, 0);
    int column_size = board.size();

    for (int i{ column_size - 1 }; i >= 0; i--) {
        int power = int_pow(3, i);
        if (state >= power) {
            board[i] = state / power;
            state %= power;
        }
    }

    return board;
}

int generate_state_index(const std::vector<int>& board) {
    int state{ 0 };
    int column_size = board.size();
    for (int i{ 0 }; i < column_size; i++) {
        state += int_pow(3, i) * board[i];
    }

    return state;
}


bool check_legal(int state, int action) {
    std::vector<int> board = generate_board(state);

    if (board[action] == 0) {
        return true;
    } else {
        return false;
    }
}

int RLmodel::pick_greedy(int state) {
    int column_size = Q_table[0].size();

    double highest{ -1000.0 };
    int highest_index{ 0 };
    for (int i{ 0 }; i < column_size; i++) {
        if (Q_table[state][i] > highest && check_legal(state, i)) {
            highest_index = i;
            highest = Q_table[state][i];
        }
    }
    return highest_index;
}

// epsilon greedy action picker
int RLmodel::pick_action(int state, double exploration_rate) {
    int column_size = Q_table[0].size();

    if (rand_01() < exploration_rate) {
        while (1) {
            int rand_action = rand_int(column_size - 1);
            if (check_legal(state, rand_action)) {
                return rand_action;
            }
        }
    } else {
        double highest{ -1000.0 };
        int highest_index{ 0 };
        for (int i{ 0 }; i < column_size; i++) {
            if (Q_table[state][i] > highest && check_legal(state, i)) {
                highest_index = i;
                highest = Q_table[state][i];
            }
        }
        return highest_index;
    }
}


// Assumes action has already been checked on legality
std::vector<int> get_next_state(int state, int action, int player) {
    std::vector<int> board = generate_board(state);
    board[action] = player;

    return board;
}

// Check reward
int status_check(int state, int action, int player) {
    std::vector<int> board = get_next_state(state, action, player);

    // check horizontal
    if (board[(action / 3) * 3] == player &&
        board[(action / 3) * 3 + 1] == player &&
        board[(action / 3) * 3 + 2] == player) {
        return 1;
    }

    // check vertical
    if (board[(action % 3)] == player &&
        board[(action % 3) + 3] == player &&
        board[(action % 3) + 6] == player) {
        return 1;
    }

    // check diagonal
    if (board[0] == player &&
        board[4] == player &&
        board[8] == player) {
        return 1;
    }

    if (board[2] == player &&
        board[4] == player &&
        board[6] == player) {
        return 1;
    }

    bool draw{ true };
    for (std::size_t i{ 0 }; i < board.size(); i++) {
        if (board[i] == 0) {
            draw = false;
        }
    }

    if (draw) {
        return 2;
    }

    return 0;
}

int switch_player(int player) {
    if (player == 1) {
        return 2;
    } else {
        return 1;
    }
}

// get new state
double RLmodel::TD_update(int state, int action, int player, double learning_rate, double discount_factor) {
    int player_reward = status_check(state, action, player);
    if (player_reward == 1) {
        return Q_table[state][action] + learning_rate * (1.0 - Q_table[state][action]);
    } else if (player_reward == 2) {
        return Q_table[state][action] + learning_rate * (0 - Q_table[state][action]);
    }

    int next_state = generate_state_index(get_next_state(state, action, player));
    int enemy_player = switch_player(player);
    int enemy_action = pick_greedy(next_state);

    int enemy_reward = status_check(next_state, enemy_action, enemy_player);
    if (enemy_reward == 1) {
        return Q_table[state][action] + learning_rate * (-1.0 - Q_table[state][action]);
    } else if (enemy_reward == 2) {
        return Q_table[state][action] + learning_rate * (0 - Q_table[state][action]);
    } else {
        next_state = generate_state_index(get_next_state(next_state, enemy_action, enemy_player));
    }

    return Q_table[state][action] +
            learning_rate *
            (discount_factor *
            TD_update(next_state, pick_greedy(next_state), switch_player(enemy_player), learning_rate, discount_factor) -
            Q_table[state][action]);
}


void RLmodel::play_game(double learning_rate, double discount_factor, double exploration_rate) {
    bool game_end{ false };
    int player{ 2 }; // This will make it so that it starts with player 1
    std::vector<int> board(9, 0);

    while (game_end == false) {
        player = switch_player(player);
        int state_index = generate_state_index(board);
        int action = pick_action(state_index, exploration_rate);
        Q_table[state_index][action] = TD_update(state_index, action, player, learning_rate, discount_factor);

        int player_reward = status_check(state_index, action, player);
        if (player_reward == 1) {
            game_end = true;
            std::vector<int> endgame_board = get_next_state(state_index, action, player);
        } else if (player_reward == 2) {
            game_end = true;
            std::vector<int> endgame_board = get_next_state(state_index, action, player);
        }
        board = get_next_state(state_index, action, player);
    }
}

// Iteration loop
void RLmodel::train(int iterations, double learning_rate, double discount_factor, double exploration_rate_LB) {

    std::cout << "Running train with:\n";
    std::cout << "Iterations: " << iterations << '\n';
    std::cout << "Learning rate: " << learning_rate << '\n';
    std::cout << "Discount factor: " << discount_factor << '\n';
    std::cout << "Exploration rate LB: " << exploration_rate_LB << '\n' << std::endl;

    // Upperbound of tic-tac-tie states
    Q_table.assign(19683, std::vector<double>(9, 0.0));
    double exploration_rate_HB = 1.0;

    // Linear exploration rate decay.
    for (int i{ 0 }; i < iterations; i++) {
        double exploration_rate = exploration_rate_HB - ((exploration_rate_HB - exploration_rate_LB) / iterations) * i;
        if (i % 10000 == 0) {
            std::cout << "Starting iteration " << i << " with exploration rate: " << exploration_rate << '\n';
        }
        play_game(learning_rate, discount_factor, exploration_rate);
    }

    std::cout << "Model trained with " << iterations << " iterations.";
}

RLmodel::RLmodel() : Q_table(19683, std::vector<double>(9, 0.0)) {}
