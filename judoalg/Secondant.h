#pragma once
#include <iostream>
#include <string>
#include "IPrintable.h"

class Secondant : public IPrintable {
public:
    std::string name;

    Secondant(const std::string& name)
        : name(name) {
    }

    void supportAthlete(const std::string& athleteName) {
        std::cout << "Секундант " << name << " підтримує спортсмена " << athleteName << "." << std::endl;
    }

    void showInfo() override {
        std::cout << "Секундант: " << name << std::endl;
    }
};
