#ifndef BATTLE_HPP
#define BATTLE_HPP

#include <vector>

#include "factory.hpp"
#include "field.hpp"
#include "robot.hpp"

class Battle {
private:
    Field& field_;
    Robot* player_;
    std::vector<Robot*> enemies_;
    std::vector<Robot*> spawned_enemies_;
    std::vector<Factory*> factories_;

    void update_enemies();
    void use_enemy_ability(Robot& enemy);
    void move_enemy(Robot& enemy);
    void restore_energy();
    void end_turn();
    void update_visibility(Robot& robot);
    void update_state();
    void assign_enemy_ability(Robot& enemy);

public:
    Battle(Field& field, Robot& player, unsigned int player_x, unsigned int player_y);
    ~Battle();

    bool add_enemy(Robot& enemy, unsigned int x, unsigned int y);
    bool step(Direction d);
    bool is_game_over() const;
    bool is_player_win() const;
    bool add_factory(unsigned int x, unsigned int y, unsigned int spawn_delay);
    bool use_ability(AbilityType type, unsigned int target_x, unsigned int target_y);
    unsigned int get_ability_choices() const;
    bool choose_ability(AbilityType type);
};

#endif
