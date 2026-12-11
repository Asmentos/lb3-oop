#ifndef GAME_HPP
#define GAME_HPP

#include "battle.hpp"
#include "levels.hpp"
#include "random.hpp"

#include <memory>
#include <functional>

enum Command {
    MOVE_UP, MOVE_DOWN, MOVE_LEFT, MOVE_RIGHT, AREA, RANGED, HEAL, TELEPORT,
    MODE, SAVE, LOAD, MENU, CHEAT
};

struct Action {
    Command command;
    int x = 0;
    int y = 0;
};

class Session {
public:
    Robot player{1};
    std::unique_ptr<Field> field;
    unsigned int level = 1;
    unsigned int modifiers = 0;
    unsigned int mode = 0;
    bool finished = false;

    virtual void run(const std::function<bool()>& turn) = 0;
    virtual bool apply(Action action) = 0;
    virtual ~Session() = default;
};

template<class Levels>
class Game : public Session {
private:
    Levels levels_;
    unsigned int difficulty_;
    bool used_ = false;
    std::vector<std::unique_ptr<Robot>> enemies_;
    std::unique_ptr<Battle> battle_;

    void start_level() {
        battle_.reset();
        enemies_.clear();
        Map map = levels_.get(level);
        field = std::make_unique<Field>(10, 10, levels_.frequency(level));
        for (unsigned int y = 0; y < 10; y++) {
            for (unsigned int x = 0; x < 10; x++) {
                if (map[y][x] == '#') {
                    field->set_passable(x, y, false);
                } else if (map[y][x] == 'P') {
                    battle_ = std::make_unique<Battle>(*field, player, x, y);
                }
            }
        }
        for (unsigned int y = 0; y < 10; y++) {
            for (unsigned int x = 0; x < 10; x++) {
                if (map[y][x] == 'E') {
                    auto enemy = std::make_unique<Robot>(2);
                    for (unsigned int i = 1; i < level + difficulty_; i++) {
                        enemy->give_exp(enemy->get_exp_for_next_lvl());
                    }
                    enemy->change_health(enemy->get_max_health());
                    battle_->add_enemy(*enemy, x, y);
                    enemies_.push_back(std::move(enemy));
                } else if (map[y][x] == 'F') {
                    battle_->add_factory(x, y, 5);
                }
            }
        }
        used_ = false;
    }

public:
    Game(unsigned int difficulty, AbilityType ability, Levels levels)
        : levels_(std::move(levels)), difficulty_(difficulty) {
        unsigned int count = 0;
        const unsigned int flags[] = {1, 2, 4, 8};
        while (count < difficulty) {
            unsigned int flag = flags[next_random() % 4];
            if ((modifiers & flag) == 0) {
                modifiers |= flag;
                count++;
            }
        }
        player.start_ability(ability);
        start_level();
    }

    void run(const std::function<bool()>& turn) override {
        while (!finished) {
            if (!turn()) {
                break;
            }
        }
    }

    bool apply(Action action) override {
        if (finished) {
            return false;
        }
        bool success = true;
        if (action.command == MODE) {
            mode = (mode + 1) % 4;
        } else if (action.command == CHEAT) {
            switch (action.x) {
                case 1: player.change_energy(player.get_max_energy()); player.change_health(player.get_max_health()); break;
                case 2: player.give_exp(100); break;
                case 3:
                    for (int i = 0; i < 4; i++) {
                        auto type = static_cast<AbilityType>(i);
                        if (!player.has_ability(type)) player.start_ability(type);
                    }
                    break;
                case 4: case 5: case 6: case 7: player.apply_status(action.x - 4); break;
                default: return false;
            }
        } else if (action.command >= AREA && action.command <= TELEPORT) {
            auto type = static_cast<AbilityType>(action.command - AREA);
            if (player.get_ability_choices() > 0) {
                if ((modifiers & 8) && player.has_ability(type)) return false;
                success = player.choose_ability(type);
            } else {
                if ((modifiers & 1) && used_) return false;
                success = battle_->use_ability(type, action.x, action.y);
                if (success) used_ = true;
            }
        } else if (action.command <= MOVE_RIGHT && player.get_ability_choices() == 0) {
            success = battle_->step(static_cast<Direction>(action.command));
            if (success) {
                used_ = false;
                if (modifiers & 2) player.random_status();
            }
        } else {
            return false;
        }
        if (!player.is_alive()) {
            finished = true;
        } else if (battle_->is_player_win()) {
            if (levels_.has_level(level + 1)) {
                level++;
                player.prepare_level(modifiers & 4);
                start_level();
            } else {
                finished = true;
            }
        }
        if ((modifiers & 8) && player.has_ability(AbilityType::AREA_ATTACK)
            && player.has_ability(AbilityType::RANGED_ATTACK) && player.has_ability(AbilityType::HEALING)
            && player.has_ability(AbilityType::TELEPORT)) {
            while (player.get_ability_choices()) player.skip_choice();
        }
        return success;
    }
};

#endif
