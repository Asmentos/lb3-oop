#include "random.hpp"
#include "battle.hpp"
#include "healing.hpp"
#include "teleport.hpp"

#include <cstdlib>

#define ENERGY_RECOVERY 5

Battle::Battle(Field& field, Robot& player, unsigned int player_x, unsigned int player_y)
    : field_(field), player_(&player) {
    field_.place_robot(*player_, player_x, player_y);
    update_visibility(*player_);
}

Battle::~Battle() {
    for (Robot* r : spawned_enemies_) {
        delete r;
    }
    for (Factory* f : factories_) {
        delete f;
    }
}

bool Battle::add_enemy(Robot& enemy, unsigned int x, unsigned int y) {
    if (field_.place_robot(enemy, x, y)) {
        assign_enemy_ability(enemy);
        enemies_.push_back(&enemy);
        return true;
    }
    return false;
}

void Battle::update_enemies() {
    for (Robot* enemy : enemies_) {
        if (!player_->is_alive()) {
            break;
        }
        if (!enemy->is_alive()) {
            continue;
        }
        use_enemy_ability(*enemy);
        move_enemy(*enemy);
        update_state();
    }
}

void Battle::use_enemy_ability(Robot& enemy) {
    if (enemy.get_health() < enemy.get_max_health()) {
        if (enemy.use_ability(AbilityType::HEALING, field_, 0, 0)) {
            return;
        }
    }

    unsigned int px;
    unsigned int py;
    unsigned int ex;
    unsigned int ey;
    if (!field_.find_robot(*player_, px, py) || !field_.find_robot(enemy, ex, ey)) {
        return;
    }

    int best_distance = std::abs(static_cast<int>(px) - static_cast<int>(ex))
                      + std::abs(static_cast<int>(py) - static_cast<int>(ey));
    unsigned int target_x = ex;
    unsigned int target_y = ey;
    for (unsigned int y = 0; y < field_.get_height(); y++) {
        for (unsigned int x = 0; x < field_.get_width(); x++) {
            int dx = static_cast<int>(x) - static_cast<int>(ex);
            int dy = static_cast<int>(y) - static_cast<int>(ey);
            if (std::abs(dx) > 5 || std::abs(dy) > 5 || !field_.is_free_coord(x, y)) {
                continue;
            }
            int distance = std::abs(static_cast<int>(px) - static_cast<int>(x))
                         + std::abs(static_cast<int>(py) - static_cast<int>(y));
            if (distance < best_distance) {
                best_distance = distance;
                target_x = x;
                target_y = y;
            }
        }
    }
    if (target_x != ex || target_y != ey) {
        enemy.use_ability(AbilityType::TELEPORT, field_, target_x, target_y);
    }
}

void Battle::move_enemy(Robot& enemy) {
    unsigned int px;
    unsigned int py;
    unsigned int ex;
    unsigned int ey;
    if (!field_.find_robot(*player_, px, py) || !field_.find_robot(enemy, ex, ey)) {
        return;
    }

    int dx = static_cast<int>(px) - static_cast<int>(ex);
    int dy = static_cast<int>(py) - static_cast<int>(ey);
    if (std::abs(dx) >= std::abs(dy)) {
        if (dx > 0) {
            field_.move_robot(enemy, RIGHT);
        } else if (dx < 0) {
            field_.move_robot(enemy, LEFT);
        }
    } else {
        if (dy > 0) {
            field_.move_robot(enemy, DOWN);
        } else if (dy < 0) {
            field_.move_robot(enemy, UP);
        }
    }
}

void Battle::restore_energy() {
    if (player_->is_alive()) {
        player_->change_energy(ENERGY_RECOVERY);
    }
    for (Robot* enemy : enemies_) {
        if (enemy->is_alive()) {
            enemy->change_energy(ENERGY_RECOVERY);
        }
    }
}

void Battle::end_turn() {
    player_->end_turn();
    for (Robot* enemy : enemies_) {
        enemy->end_turn();
    }
    update_state();
    restore_energy();
}

bool Battle::step(Direction d) {
    if (is_game_over()) {
        return false;
    }

    if (player_->can_move()) {
        if (!field_.move_robot(*player_, d)) {
            return false;
        }
    }
    update_state();

    for (Factory* factory : factories_) {
        Robot* new_enemy = factory->tick(field_);
        if (new_enemy != nullptr) {
            assign_enemy_ability(*new_enemy);
            enemies_.push_back(new_enemy);
            spawned_enemies_.push_back(new_enemy);
        }
    }

    update_enemies();
    end_turn();
    return true;
}

bool Battle::is_player_win() const {
    if (enemies_.empty()) {
        return false;
    }
    for (const Robot* enemy : enemies_) {
        if (enemy->is_alive()) {
            return false;
        }
    }
    return true;
}

bool Battle::is_game_over() const {
    return !player_->is_alive() || is_player_win();
}

void Battle::update_visibility(Robot& robot) {
    unsigned int rx;
    unsigned int ry;
    unsigned int r = robot.get_vis_range();
    if (!field_.find_robot(robot, rx, ry)) {
        return;
    }

    unsigned int min_x = 0;
    if (rx >= r) {
        min_x = rx - r;
    }
    unsigned int min_y = 0;
    if (ry >= r) {
        min_y = ry - r;
    }
    unsigned int max_x = std::min(rx + r, field_.get_width() - 1);
    unsigned int max_y = std::min(ry + r, field_.get_height() - 1);

    for (unsigned int y = 0; y < field_.get_height(); y++) {
        for (unsigned int x = 0; x < field_.get_width(); x++) {
            if (min_x <= x && x <= max_x && min_y <= y && y <= max_y) {
                field_.set_explored(x, y, true);
            } else if (!field_.is_passable(x, y) && field_.is_explored(x, y)) {
            } else {
                field_.set_explored(x, y, false);
            }
        }
    }
}

bool Battle::add_factory(unsigned int x, unsigned int y, unsigned int spawn_delay) {
    if (field_.spawn_factory(x, y)) {
        Factory* f = new Factory(x, y, spawn_delay);
        factories_.push_back(f);
        return true;
    }
    return false;
}

unsigned int Battle::get_ability_choices() const {
    return player_->get_ability_choices();
}

bool Battle::choose_ability(AbilityType type) {
    return player_->choose_ability(type);
}

void Battle::assign_enemy_ability(Robot& enemy) {
    if (next_random() % 2 == 0) {
        enemy.add_ability(AbilityType::HEALING, new Healing);
    } else {
        enemy.add_ability(AbilityType::TELEPORT, new Teleport);
    }
}

void Battle::update_state() {
    for (Robot* enemy : enemies_) {
        unsigned int x;
        unsigned int y;
        if (!enemy->is_alive() && field_.find_robot(*enemy, x, y)) {
            player_->give_exp(20);
        }
    }
    field_.remove_dead_robots();
    update_visibility(*player_);
}

bool Battle::use_ability(AbilityType type, unsigned int target_x, unsigned int target_y) {
    if (is_game_over()) {
        return false;
    }
    if (!player_->use_ability(type, field_, target_x, target_y)) {
        return false;
    }

    update_state();
    return true;
}
