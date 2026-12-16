#pragma once
#include <iostream>
#include <string>
#include "IPrintable.h"

class Coach : public IPrintable {
public:
    std::string name;
    int experience;
    int trainingCount = 0;

    Coach(const std::string& name, int experience)
        : name(name), experience(experience) {
    }

    void conductTraining() {
        trainingCount++;
        std::cout << "Тренер " << name << " провів тренування." << std::endl;
    }

    void showInfo() override {
        std::cout << "Тренер: " << name << std::endl;
        std::cout << "Досвід: " << experience << " років" << std::endl;
        std::cout << "Проведено тренувань: " << trainingCount << std::endl << std::endl;
    }
};
