#include "input.hpp"
#include "render.hpp"
#include "save.hpp"

#include <ctime>
#include <fstream>
#include <sstream>

static int choice(const char* prompt, int maximum) {
    std::string line;
    while (true) {
        std::cout << prompt << "\n> ";
        if (!std::getline(std::cin, line)) return 0;
        if (line.size() == 1 && line[0] >= '0' && line[0] <= '0' + maximum) {
            return line[0] - '0';
        }
    }
}

template<bool FromFile>
void play(Input& input, Record& record, std::unique_ptr<Session>& game) {
    Render<FromFile> render;
    const char* names[] = {"удар вокруг", "дальний удар", "лечение", "телепортация"};
    const char* modifiers[] = {"одна способность за ход", "случайный статус каждый ход",
                               "статусы сохраняются", "без улучшений"};
    const char* statuses[] = {"замедление", "перегрузка", "горение", "щит"};
    std::string line;
    std::unique_ptr<Session> loaded;
    auto turn = [&]() {
        Robot& player = game->player;
        std::cout << "\nУровень " << game->level << " | HP " << player.get_health()
                  << '/' << player.get_max_health() << " | Энергия " << player.get_energy()
                  << " | Ранг " << player.get_lvl() << " | Опыт " << player.get_exp() << '\n';
        render.rendering(*game);
        for (int i = 0; i < 4; i++) {
            if (game->modifiers & (1u << i)) std::cout << modifiers[i] << '\n';
            if (player.has_active_status(static_cast<StatusType>(i))) std::cout << statuses[i] << '\n';
        }
        if (player.get_ability_choices()) std::cout << "Выберите способность или улучшение.\n";
        for (int i = 0; i < 4; i++) {
            std::cout << input.key(static_cast<Command>(AREA + i)) << " - " << names[i]
                      << " (lvl " << player.get_ability_lvl(static_cast<AbilityType>(i)) << ") ";
        }
        std::cout << "\nДля дальнего удара и телепортации укажите x y.\n"
                  << input.key(MOVE_UP) << '/' << input.key(MOVE_LEFT) << '/'
                  << input.key(MOVE_DOWN) << '/' << input.key(MOVE_RIGHT) << " - ход, "
                  << input.key(MODE) << " - подсветка, " << input.key(SAVE) << " - сохранить, "
                  << input.key(LOAD) << " - загрузить, " << input.key(MENU) << " - меню, "
                  << input.key(CHEAT) << " - читы\n> ";
        if (!std::getline(std::cin, line)) return false;
        Action action{};
        if (!input.parse(line, action)) {
            std::cout << "Неизвестная команда.\n";
            return true;
        }
        try {
            if (action.command == MENU) return false;
            if (action.command == SAVE) {
                Save::write(record);
                std::cout << "Игра сохранена.\n";
            } else if (action.command == LOAD) {
                Record saved = Save::read();
                loaded = Save::restore(saved);
                record = std::move(saved);
                std::cout << "Игра загружена.\n";
                return false;
            } else {
                if (action.command == CHEAT && action.x == -1) {
                    action.x = choice("1 - восстановиться, 2 - +100 опыта, 3 - все способности, "
                                      "4-7 - статусы, 0 - назад", 7);
                    if (action.x == 0) return true;
                }
                if ((action.command == RANGED || action.command == TELEPORT)
                    && action.x < 0 && !player.get_ability_choices()) {
                    std::cout << "Введите координаты от 0 до 9.\n";
                    return true;
                }
                bool result = game->apply(action);
                record.actions.push_back(action);
                std::cout << (result ? "Действие выполнено.\n" : "Действие не выполнено.\n");
            }
        } catch (const std::exception& error) {
            std::cout << error.what() << '\n';
        }
        return true;
    };
    while (true) {
        game->run(turn);
        if (!loaded) break;
        game = std::move(loaded);
    }
    if (!game->finished) return;
    render.rendering(*game);
    std::cout << (game->player.is_alive() ? "Победа\n" : "Поражение\n");
}

int main() {
    Input input;
    if (!input.configure()) std::cout << "Установлено управление по умолчанию.\n";
    while (true) {
        int command = choice("1 - новая игра, 2 - загрузить, 0 - выход", 2);
        if (!command) return 0;
        try {
            Record record{};
            if (command == 1) {
                record.seed = static_cast<unsigned int>(std::time(nullptr));
                record.strategy = choice("1 - фиксированные, 2 - случайные, 3 - бесконечные, 0 - назад", 3);
                if (!record.strategy) continue;
                if (record.strategy == 1) {
                    std::ifstream file("levels.txt");
                    std::ostringstream data;
                    data << file.rdbuf();
                    record.maps = data.str();
                }
                record.difficulty = choice("1 - легко, 2 - обычно, 3 - сложно, 0 - назад", 3) - 1;
                if (record.difficulty < 0) continue;
                record.ability = choice("1 - удар вокруг, 2 - дальний удар, 3 - лечение, 4 - телепортация, 0 - назад", 4) - 1;
                if (record.ability < 0) continue;
            } else {
                record = Save::read();
            }
            auto game = Save::restore(record);
            int style = choice("1 - обычная визуализация, 2 - из файла, 0 - назад", 2);
            if (style == 1) play<false>(input, record, game);
            if (style == 2) play<true>(input, record, game);
        } catch (const std::exception& error) {
            std::cout << error.what() << '\n';
        }
    }
}
