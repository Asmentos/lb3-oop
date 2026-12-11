#ifndef TELEPORT_HPP
#define TELEPORT_HPP

#include "ability.hpp"

class Teleport: public Ability {
private:
    unsigned int radius_ = 5;
    unsigned int energy_cost_ = 10;
    unsigned int lvl_ = 1;
public:
    unsigned int get_energy_cost() const override;
    unsigned int get_lvl() const override;
    void upgrade() override;
    bool use(Robot& user, Field& field, unsigned int target_x, unsigned int target_y) override;
};

#endif
