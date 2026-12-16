#pragma once
#include <iostream>
#include <string>
#include "IFighter.h"
#include "IPrintable.h"
#include "JudoRules.h"

class Athlete : public IFighter, public IPrintable {
public:
    std::string name;
    int age;
    double weight;
    std::string belt;
    int trainingCount = 0;
    int score = 0;

    Athlete(const std::string& name, int age, double weight, const std::string& belt)
        : name(name), age(age), weight(weight), belt(belt) {
    }

    void train() {
        trainingCount++;
    }

    std::string getName() override {
        return name;
    }

    std::string getBelt() override {
        return belt;
    }

    int getSkill() override {
        return getBeltLevel(belt) * 10 + trainingCount * 2;
    }

    int getScore() override {
        return score;
    }

    void addPoints(int points) override {
        if (points > 0) {
            score += points;
        }
    }

    void showInfo() override {
        std::cout << "Ім'я: " << name << std::endl;
        std::cout << "Вік: " << age << std::endl;
        std::cout << "Вага: " << weight << " кг" << std::endl;
        std::cout << "Пояс: " << belt << std::endl;
        std::cout << "Тренувань: " << trainingCount << std::endl;
        std::cout << "Бали: " << score << std::endl << std::endl;
    }
};
