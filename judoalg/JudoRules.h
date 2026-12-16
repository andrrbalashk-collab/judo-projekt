#pragma once
#include <string>

const int IPPON_POINTS = 10;
const int WAZA_ARI_POINTS = 7;

const int ATTACKS_PER_FIGHT = 6;

inline int getBeltLevel(const std::string& belt) {
    if (belt == "Білий") return 1;
    if (belt == "Жовтий") return 2;
    if (belt == "Помаранчевий") return 3;
    if (belt == "Зелений") return 4;
    if (belt == "Синій") return 5;
    if (belt == "Коричневий") return 6;
    if (belt == "Чорний") return 7;
    return 1;
}
