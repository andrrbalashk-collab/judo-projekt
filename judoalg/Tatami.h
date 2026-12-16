#pragma once
#include <iostream>
#include <string>
#include "IPrintable.h"

class Tatami : public IPrintable {
public:
    double length;
    double width;
    std::string condition;

    Tatami(double length = 8.0, double width = 8.0, const std::string& condition = "Добрий")
        : length(length), width(width), condition(condition) {
    }

    double getArea() {
        return length * width;
    }

    void showInfo() override {
        std::cout << "Довжина татамі: " << length << " м" << std::endl;
        std::cout << "Ширина татамі: " << width << " м" << std::endl;
        std::cout << "Стан татамі: " << condition << std::endl;
        std::cout << "Площа: " << getArea() << " кв. м" << std::endl;
    }
};
