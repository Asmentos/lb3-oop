#ifndef ROBOT_HPP
#define ROBOT_HPP

#include <map>
#include "status.hpp"

class Ability;
class Field;

enum class AbilityType {
    AREA_ATTACK,
    RANGED_ATTACK,
    HEALING,
    TELEPORT
};



class Robot {

private:
    unsigned int team_id_;

    unsigned int max_health_ = 100;
    unsigned int health_;
    unsigned int attack_ = 10;
    unsigned int max_energy_ = 30;
    unsigned int energy_;
    unsigned int speed_ = 1;

    unsigned int exp_ = 0;
    unsigned int lvl_ = 1;

    unsigned int exp_for_next_lvl_;

    unsigned int vis_range_ = 3;

    bool alive_ = true;

    void restore_health(unsigned int n);
    void take_damage(unsigned int n);
    void restore_energy(unsigned int n);
    void reduce_energy(unsigned int n);
    void lvl_up();

    std::map<AbilityType, Ability*> abilities_;
    unsigned int ability_choices_ = 0;
    std::map<StatusType, Status*> statuses_;


public:
    Robot(unsigned int team_id);
    ~Robot();
    Robot(const Robot&) = delete;
    Robot& operator=(const Robot&) = delete;

    void prepare_level(bool keep_statuses);
    void random_status();
    void apply_status(unsigned int type);
    void start_ability(AbilityType type);
    void skip_choice();
    void change_health(int n);
    void change_energy(int n);
    void give_exp(unsigned int n);
    unsigned int get_exp() const;
    unsigned int get_exp_for_next_lvl() const;
    bool is_alive() const;
    unsigned int get_health() const;
    unsigned int get_max_health() const;
    unsigned int get_energy() const;
    unsigned int get_max_energy() const;
    unsigned int get_team_id() const;
    unsigned int get_attack() const;
    unsigned int get_lvl() const;
    unsigned int get_speed() const;
    unsigned int get_vis_range() const;
    void interact(Robot& target);

    void add_ability(AbilityType type, Ability* ability);
    bool use_ability(AbilityType type, Field& field, unsigned int target_x, unsigned int target_y);
    unsigned int get_ability_choices() const;
    bool has_ability(AbilityType type) const;
    unsigned int get_ability_lvl(AbilityType type) const;
    bool choose_ability(AbilityType type);
    bool add_status(Status* status);
    bool can_move() const;
    bool has_active_status(StatusType type) const;
    void end_turn();
};

#endif
