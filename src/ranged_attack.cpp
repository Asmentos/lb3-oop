#include "ranged_attack.hpp"
#include "burning.hpp"

unsigned int RangedAttack::get_energy_cost() const {
    return energy_cost_;
}

unsigned int RangedAttack::get_lvl() const {
    return lvl_;
}

void RangedAttack::upgrade() {
    lvl_++;
    damage_ += 5;
}

bool RangedAttack::use(Robot& user, Field& field, unsigned int target_x, unsigned int target_y) {
    unsigned int user_x;
    unsigned int user_y;
    if (!field.find_robot(user, user_x, user_y)) {
        return false;
    }
    if (!field.is_valid_coord(target_x, target_y)) {
        return false;
    }

    int dx = static_cast<int>(target_x) - static_cast<int>(user_x);
    int dy = static_cast<int>(target_y) - static_cast<int>(user_y);
    int radius = static_cast<int>(radius_);
    if (dx < -radius || dx > radius || dy < -radius || dy > radius) {
        return false;
    }

    Robot* target = field.get_robot(target_x, target_y);
    if (target == nullptr || target == &user || !target->is_alive()) {
        return false;
    }

    target->change_health(-static_cast<int>(damage_));
    if (target->is_alive()) {
        target->add_status(new Burning(3));
    }
    return true;
}
