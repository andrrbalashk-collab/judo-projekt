#pragma once
#include <iostream>
#include <string>

class Training {
public:
    std::string type;
    int duration;
    int athleteCount = 0;

    Training(const std::string& type, int duration)
        : type(type), duration(duration) {
    }

    void startTraining(int count) {
        athleteCount = count;
        std::cout << std::endl << "=== ТРЕНУВАННЯ РОЗПОЧАТО ===" << std::endl;
        std::cout << "Тип: " << type << std::endl;
        std::cout << "Тривалість: " << duration << " хвилин" << std::endl;
        std::cout << "Спортсменів: " << athleteCount << std::endl;
    }

    void finishTraining() {
        std::cout << "Тренування завершено!" << std::endl << std::endl;
    }
};
