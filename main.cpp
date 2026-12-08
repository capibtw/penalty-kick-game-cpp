#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <vector>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

namespace {

const int ZONE_COUNT = 18;
const int SHOTS_PER_MATCH = 5;
const std::string HISTORY_FILE = "match_history.txt";

int readNumber(const std::string& prompt, int minimum, int maximum) {
    int number;

    while (true) {
        std::cout << prompt;

        if (std::cin >> number && number >= minimum && number <= maximum) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return number;
        }

        std::cout << "Введите число от " << minimum << " до " << maximum << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

void showGoal() {
    std::cout << "\n          ЛЕВЫЕ 9 ЗОН           ПРАВЫЕ 9 ЗОН\n";
    std::cout << "     +------+------+------+  +------+------+------+\n";

    for (int row = 0; row < 3; ++row) {
        std::cout << "     ";
        for (int column = 0; column < 6; ++column) {
            const int zone = row * 6 + column + 1;
            std::cout << "| " << std::setw(2) << std::setfill('0') << zone << "   ";
            if (column == 2) {
                std::cout << "| ";
            }
        }
        std::cout << "|\n     +------+------+------+  +------+------+------+\n";
    }

    std::cout << "      верхние зоны: 1-6, средние: 7-12, нижние: 13-18\n\n";
}

std::string describeZone(int zone) {
    const int row = (zone - 1) / 6;
    const int columnInHalf = ((zone - 1) % 6) % 3;
    const bool isRightHalf = ((zone - 1) % 6) >= 3;

    const std::string side = isRightHalf ? "правая" : "левая";
    const std::string height = row == 0 ? "верхняя" : (row == 1 ? "средняя" : "нижняя");
    const std::string part = columnInHalf == 0 ? "ближняя к краю" :
                             (columnInHalf == 1 ? "центральная" : "дальняя от края");

    return side + " сторона, " + height + " часть, " + part;
}

std::vector<int> goalkeeperCoverage(int goalkeeperZone) {
    const int row = (goalkeeperZone - 1) / 6;
    const int column = (goalkeeperZone - 1) % 6;
    std::vector<int> zones;

    zones.push_back(goalkeeperZone);
    if (column > 0) {
        zones.push_back(goalkeeperZone - 1);
    }
    if (column < 5) {
        zones.push_back(goalkeeperZone + 1);
    }
    if (row > 0) {
        zones.push_back(goalkeeperZone - 6);
    }
    if (row < 2) {
        zones.push_back(goalkeeperZone + 6);
    }

    return zones;
}

std::string describeSave(int playerZone, int goalkeeperZone) {
    if (playerZone == goalkeeperZone) {
        return "телом";
    }

    const int playerRow = (playerZone - 1) / 6;
    const int goalkeeperRow = (goalkeeperZone - 1) / 6;
    if (playerRow == goalkeeperRow) {
        return playerRow == 2 ? "ногой" : "рукой";
    }

    return "телом";
}

void showRules() {
    std::cout << "\nПравила игры\n";
    std::cout << "1. В матче выполняется пять ударов.\n";
    std::cout << "2. Перед каждым ударом выберите одну из 18 зон ворот.\n";
    std::cout << "3. Вратарь случайно выбирает зону для прыжка.\n";
    std::cout << "4. Вратарь закрывает выбранную зону и соседние зоны в пределах досягаемости.\n";
    std::cout << "5. Он может дотянуться до мяча рукой, корпусом или ногой.\n";
    std::cout << "6. Если удар попал в закрытую зону, это сейв; иначе засчитывается гол.\n";
    std::cout << "7. После матча результат сохраняется в файл match_history.txt.\n\n";
}

void showHistory() {
    std::ifstream file(HISTORY_FILE);
    if (!file) {
        std::cout << "Сохранённых матчей пока нет.\n\n";
        return;
    }

    std::string line;
    int matchNumber = 1;
    std::cout << "\nИстория матчей\n";
    while (std::getline(file, line)) {
        std::cout << matchNumber << ". " << line << '\n';
        ++matchNumber;
    }

    if (matchNumber == 1) {
        std::cout << "Сохранённых матчей пока нет.\n";
    }
    std::cout << '\n';
}

void saveResult(int goals, int saves) {
    std::ofstream file(HISTORY_FILE, std::ios::app);
    if (!file) {
        std::cout << "Не удалось сохранить результат матча.\n";
        return;
    }

    file << "Голы: " << goals << " из " << SHOTS_PER_MATCH
         << "; сейвы: " << saves << '\n';
    std::cout << "Результат сохранён.\n";
}

void playMatch(std::mt19937& generator) {
    std::uniform_int_distribution<int> chooseZone(1, ZONE_COUNT);
    int goals = 0;
    int saves = 0;

    std::cout << "\nМатч начался! Всего ударов: " << SHOTS_PER_MATCH << ".\n";

    for (int shot = 1; shot <= SHOTS_PER_MATCH; ++shot) {
        showGoal();
        std::cout << "Удар " << shot << " из " << SHOTS_PER_MATCH << ".\n";
        const int playerZone = readNumber("Выберите зону (1-18): ", 1, ZONE_COUNT);
        const int goalkeeperZone = chooseZone(generator);
        const std::vector<int> coveredZones = goalkeeperCoverage(goalkeeperZone);

        std::cout << "Вы выбрали зону " << playerZone << " (" << describeZone(playerZone) << ").\n";
        std::cout << "Вратарь прыгнул в зону " << goalkeeperZone << " ("
                  << describeZone(goalkeeperZone) << ").\n";
        std::cout << "В пределах досягаемости вратаря зоны: ";
        for (std::size_t index = 0; index < coveredZones.size(); ++index) {
            if (index > 0) {
                std::cout << ", ";
            }
            std::cout << coveredZones[index];
        }
        std::cout << ".\n";

        if (std::find(coveredZones.begin(), coveredZones.end(), playerZone) != coveredZones.end()) {
            ++saves;
            std::cout << "СЕЙВ! Вратарь отбил мяч "
                      << describeSave(playerZone, goalkeeperZone) << ".\n";
        } else {
            ++goals;
            std::cout << "ГОЛ!\n";
        }

        std::cout << "Текущий счёт: голы " << goals << ", сейвы " << saves << ".\n\n";
    }

    std::cout << "Матч завершён. Ты забил " << goals << " из " << SHOTS_PER_MATCH
              << " ударов. Сейвов вратаря: " << saves << ".\n";
    saveResult(goals, saves);
    std::cout << '\n';
}

} // namespace

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::random_device randomDevice;
    std::mt19937 generator(randomDevice());

    while (true) {
        std::cout << "ПЕНАЛЬТИ — игра на точность\n";
        std::cout << "1. Начать матч\n";
        std::cout << "2. Правила\n";
        std::cout << "3. История матчей\n";
        std::cout << "0. Выход\n";

        const int choice = readNumber("Выберите пункт: ", 0, 3);
        if (choice == 0) {
            std::cout << "До встречи!\n";
            return 0;
        }
        if (choice == 1) {
            playMatch(generator);
        } else if (choice == 2) {
            showRules();
        } else {
            showHistory();
        }
    }
}
