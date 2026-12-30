#pragma once
#include <vector>

int switch_player(int player);
int status_check(int state, int action, int player);
bool check_legal(int state, int action);
std::vector<int> get_next_state(int state, int action, int player);
int generate_state_index(const std::vector<int>& board);

class RLmodel {
public:
    RLmodel();
    void train(int iterations, double learning_rate, double discount_factor, double exploration_rate_LB);
    int pick_greedy(int state);

private:
    std::vector<std::vector<double>> Q_table;
    void play_game(double learning_rate, double discount_factor, double exploration_rate);
    double TD_update(int state, int action, int player, double learning_rate, double discount_factor);
    int pick_action(int state, double exploration_rate);
};