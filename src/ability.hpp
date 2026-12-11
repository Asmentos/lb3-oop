#ifndef ABILITY_HPP
#define ABILITY_HPP

#include "robot.hpp"
#include "field.hpp"

class Ability {
public:
	virtual ~Ability() = 0;

	virtual bool use(Robot& user, Field& field, unsigned int target_x, unsigned int target_y) = 0;

	virtual unsigned int get_energy_cost() const = 0;
	virtual unsigned int get_lvl() const = 0;
	virtual void upgrade() = 0;
};

#endif
