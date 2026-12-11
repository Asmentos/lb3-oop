#include "teleport.hpp"

unsigned int Teleport::get_energy_cost() const {
    return energy_cost_;
}

unsigned int Teleport::get_lvl() const {
    return lvl_;
}

void Teleport::upgrade() {
    lvl_++;
    if (energy_cost_ > 1) {
        energy_cost_--;
    }
}

bool Teleport::use(Robot& user, Field& field, unsigned int target_x, unsigned int target_y) {
    unsigned int user_x;
    unsigned int user_y;
    if (!field.find_robot(user, user_x, user_y)) {
        return false;
    }
    if (!field.is_free_coord(target_x, target_y)) {
        return false;
    }

    int dx = static_cast<int>(target_x) - static_cast<int>(user_x);
    int dy = static_cast<int>(target_y) - static_cast<int>(user_y);
    int radius = static_cast<int>(radius_);
    if (dx < -radius || dx > radius || dy < -radius || dy > radius) {
        return false;
    }

    return field.teleport_robot(user, target_x, target_y);
}
