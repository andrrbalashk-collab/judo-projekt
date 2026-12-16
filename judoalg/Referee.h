#pragma once
#include <iostream>
#include <string>
#include "IPrintable.h"

class Referee : public IPrintable {
public:
    std::string name;
    int experience;

    Referee(const std::string& name, int experience)
        : name(name), experience(experience) {
    }

    void judgeFight() {
        std::cout << "Рефері " << name << " обслуговує поєдинок." << std::endl;
    }

    void showInfo() override {
        std::cout << "Рефері: " << name << std::endl;
        std::cout << "Досвід: " << experience << " років" << std::endl;
    }
};
