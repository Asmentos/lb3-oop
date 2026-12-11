#include "random.hpp"
#include "slowing.hpp"
#include "overload.hpp"
#include "shield.hpp"
#include "burning.hpp"
#include "robot.hpp"
#include "ability.hpp"
#include "status.hpp"
#include "healing.hpp"
#include "teleport.hpp"
#include "area_attack.hpp"
#include "ranged_attack.hpp"

Robot::Robot(unsigned int team_id)
    : team_id_(team_id), health_(100), energy_(30), exp_for_next_lvl_(get_exp_for_next_lvl()) {}

Robot::~Robot() {
    for (auto& ability : abilities_) {
        delete ability.second;
    }
    for (auto& status : statuses_) {
        delete status.second;
    }
}

void Robot::restore_health(unsigned int n) {
    if (n > max_health_ - health_) {
        health_ = max_health_;
    } else {
        health_ += n;
    }
}

void Robot::take_damage(unsigned int n) {
    for (auto& status : statuses_) {
        n = status.second->absorb_damage(n);
    }

    if (health_ <= n) {
        health_ = 0;
        alive_ = false;
    } else {
        health_ -= n;
    }
}

void Robot::restore_energy(unsigned int n) {
    if (n > max_energy_ - energy_) {
        energy_ = max_energy_;
    } else {
        energy_ += n;
    }
}

void Robot::reduce_energy(unsigned int n) {
    if (energy_ <= n) {
        energy_ = 0;
    } else {
        energy_ -= n;
    }
}

unsigned int Robot::get_exp_for_next_lvl() const {
    return 30 + lvl_ * 10;
}

unsigned int Robot::get_exp() const {
    return exp_;
}

void Robot::lvl_up() {
    exp_ = 0;
    max_health_ += 10;
    max_energy_ += 5;
    attack_ += 1;
    lvl_ += 1;
    speed_ += 1;
    exp_for_next_lvl_ = get_exp_for_next_lvl();
    ability_choices_++;
}

void Robot::change_health(int n) {
    if (!alive_) {
        return;
    }
    if (n >= 0) {
        unsigned int u = static_cast<unsigned int>(n);
        restore_health(u);
    } else {
        unsigned int u = static_cast<unsigned int>(-n);
        take_damage(u);
    }
}

void Robot::change_energy(int n) {
    if (!alive_) {
        return;
    }
    if (n >= 0) {
        unsigned int u = static_cast<unsigned int>(n);
        restore_energy(u);
    } else {
        unsigned int u = static_cast<unsigned int>(-n);
        reduce_energy(u);
    }
}

void Robot::give_exp(unsigned int n) {
    if (!alive_) {
        return;
    }
    if (n >= exp_for_next_lvl_ - exp_) {
        n -= exp_for_next_lvl_ - exp_;
        lvl_up();
        if (n > 0) {
            give_exp(n);
        }
    } else {
        exp_ += n;
    }
}

bool Robot::is_alive() const {
    return alive_;
}

unsigned int Robot::get_health() const {
    return health_;
}

unsigned int Robot::get_max_health() const {
    return max_health_;
}

unsigned int Robot::get_energy() const {
    return energy_;
}

unsigned int Robot::get_max_energy() const {
    return max_energy_;
}

unsigned int Robot::get_team_id() const {
    return team_id_;
}

unsigned int Robot::get_attack() const {
    return attack_;
}

unsigned int Robot::get_lvl() const {
    return lvl_;
}

unsigned int Robot::get_speed() const {
    return speed_;
}

void Robot::interact(Robot& target) {
    if (!alive_ || !target.alive_ || this == &target) {
        return;
    }
    if (target.team_id_ == team_id_) {
        target.restore_health(10);
    } else {
        target.take_damage(get_attack());
    }
}

unsigned int Robot::get_vis_range() const {
    return vis_range_;
}

void Robot::add_ability(AbilityType type, Ability* ability) {
    if (ability == nullptr) {
        return;
    }
    auto it = abilities_.find(type);
    if (it != abilities_.end()) {
        if (it->second != ability) {
            delete ability;
        }
        return;
    }
    abilities_[type] = ability;
}

unsigned int Robot::get_ability_choices() const {
    return ability_choices_;
}

bool Robot::has_ability(AbilityType type) const {
    return abilities_.contains(type);
}

unsigned int Robot::get_ability_lvl(AbilityType type) const {
    auto it = abilities_.find(type);
    if (it == abilities_.end()) {
        return 0;
    }
    return it->second->get_lvl();
}

bool Robot::choose_ability(AbilityType type) {
    if (ability_choices_ == 0) {
        return false;
    }
    if (has_ability(type)) {
        abilities_.at(type)->upgrade();
    } else {
        switch (type) {
            case AbilityType::HEALING:
                add_ability(type, new Healing);
                break;
            case AbilityType::TELEPORT:
                add_ability(type, new Teleport);
                break;
            case AbilityType::AREA_ATTACK:
                add_ability(type, new AreaAttack);
                break;
            case AbilityType::RANGED_ATTACK:
                add_ability(type, new RangedAttack);
                break;
            default:
                return false;
        }

    }
    ability_choices_--;
    return true;
}

bool Robot::use_ability(AbilityType type, Field& field, unsigned int target_x, unsigned int target_y) {
    if (!alive_) {
        return false;
    }

    for (auto i = statuses_.begin(); i != statuses_.end(); i++) {
        Status* status = i->second;

        if (status->blocks_ability()) {
            if (status->is_finished()) {
                delete status;
                statuses_.erase(i);
            }
            return false;
        }
    }

    auto it = abilities_.find(type);
    if (it == abilities_.end()) {
        return false;
    }

    Ability* ability = it->second;
    if (energy_ < ability->get_energy_cost()) {
        return false;
    }
    if (!ability->use(*this, field, target_x, target_y)) {
        return false;
    }
    reduce_energy(ability->get_energy_cost());
    return true;
}

bool Robot::add_status(Status* status) {
    if (status == nullptr) {
        return false;
    }
    StatusType type = status->get_type();
    auto it = statuses_.find(type);
    if (it != statuses_.end()) {
        if (it->second != status) {
            it->second->merge(*status);
            delete status;
        }
    } else {
        statuses_[type] = status;
    }
    return true;
}

bool Robot::has_active_status(StatusType type) const {
    auto it = statuses_.find(type);
    return it != statuses_.end() && !it->second->is_finished();
}

bool Robot::can_move() const {
    if (!alive_) {
        return false;
    }
    for (const auto& status : statuses_) {
        if (status.second->blocks_movement()) {
            return false;
        }
    }
    return true;
}

void Robot::end_turn() {
    if (!alive_) {
        return;
    }
    for (auto& status : statuses_) {
        status.second->end_turn(*this);
    }
    for (auto it = statuses_.begin(); it != statuses_.end();) {
        if (it->second->is_finished()) {
            delete it->second;
            it = statuses_.erase(it);
        } else {
            it++;
        }
    }
}

void Robot::prepare_level(bool keep_statuses) {
    energy_ = max_energy_;
    if (!keep_statuses) {
        for (auto& status : statuses_) {
            delete status.second;
        }
        statuses_.clear();
    }
}

void Robot::start_ability(AbilityType type) {
    ability_choices_++;
    choose_ability(type);
}

void Robot::skip_choice() {
    ability_choices_--;
}

void Robot::random_status() {
    apply_status(next_random() % 4);
}

void Robot::apply_status(unsigned int type) {
    switch (type) {
        case 0: add_status(new Slowing); break;
        case 1: add_status(new Overload); break;
        case 2: add_status(new Burning(3)); break;
        case 3: add_status(new Shield(10)); break;
    }
}
