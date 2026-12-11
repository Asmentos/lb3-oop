#include "area_attack.hpp"
#include "overload.hpp"

unsigned int AreaAttack::get_energy_cost() const {
    return energy_cost_;
}

unsigned int AreaAttack::get_lvl() const {
    return lvl_;
}

void AreaAttack::upgrade() {
    lvl_++;
    radius_++;
}

bool AreaAttack::use(Robot& user, Field& field, unsigned int target_x, unsigned int target_y) {
    unsigned int user_x;
    unsigned int user_y;
    if (!field.find_robot(user, user_x, user_y)) {
        return false;
    }
    int radius = static_cast<int>(radius_);
    for (int i = -radius; i <= radius; i++) {
        for (int j = -radius; j <= radius; j++) {
            if (i == 0 && j == 0) {
                continue;
            }

            int x = static_cast<int>(user_x) + i;
            int y = static_cast<int>(user_y) + j;
            if (x < 0 || y < 0 || !field.is_valid_coord(x, y)) {
                continue;
            }

            Robot* target = field.get_robot(x, y);
            if (target != nullptr) {
                target->change_health(-static_cast<int>(damage_));
                if (target->is_alive()) {
                    target->add_status(new Overload);
                }
            }
        }
    }
    return true;

}
