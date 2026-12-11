#include "healing.hpp"
#include "shield.hpp"

unsigned int Healing::get_energy_cost() const {
    return energy_cost_;
}

unsigned int Healing::get_lvl() const {
    return lvl_;
}

void Healing::upgrade() {
    lvl_++;
    healing_amount_ += 5;
}

bool Healing::use(Robot& user, Field& field, unsigned int target_x, unsigned int target_y) {
    unsigned int heal = user.get_max_health() - user.get_health();

    if (healing_amount_ > heal) {
        unsigned int shield_power = healing_amount_ - heal;
        user.add_status(new Shield(shield_power));
    }
    user.change_health(healing_amount_);
    return true;
}
