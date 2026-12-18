#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Athlete.h"
#include "Coach.h"
#include "ILogger.h"
#include "IPrintable.h"
#include "Training.h"

class JudoGym : public IPrintable {
public:
    std::string name;
    int capacity;
    std::vector<Athlete> athletes;
    std::vector<Coach> coaches;
    ILogger* logger = nullptr;

    JudoGym(const std::string& name, int capacity)
        : name(name), capacity(capacity) {
        athletes.reserve(capacity);
    }

    // Поки логер не задано (nullptr), зал нічого не записує
    void setLogger(ILogger* newLogger) {
        logger = newLogger;
    }

    void addAthlete(const Athlete& athlete) {
        if (getAthleteCount() < capacity) {
            athletes.push_back(athlete);
            std::cout << athlete.name << " доданий до залу." << std::endl;
            if (logger) logger->info(athlete.name + " доданий до залу.");
        }
        else {
            std::cout << "Зал заповнений!" << std::endl;
            if (logger) logger->warning("Зал заповнений, " + athlete.name + " не доданий.");
        }
    }

    void addCoach(const Coach& coach) {
        coaches.push_back(coach);
        std::cout << coach.name << " доданий як тренер." << std::endl;
        if (logger) logger->info(coach.name + " доданий як тренер.");
    }

    void conductTraining(Training& training) {
        training.startTraining(getAthleteCount());
        for (Coach& coach : coaches) {
            coach.conductTraining();
        }
        trainAllAthletes();
        training.finishTraining();
        if (logger) logger->info("Проведено тренування \"" + training.type + "\", спортсменів: "
                                 + std::to_string(getAthleteCount()) + ".");
    }

    void trainAllAthletes() {
        for (Athlete& athlete : athletes) {
            athlete.train();
        }
    }

    int getAthleteCount() {
        return static_cast<int>(athletes.size());
    }

    void showAthletes() {
        std::cout << std::endl << "=== СПОРТСМЕНИ ===" << std::endl;
        for (Athlete& athlete : athletes) {
            athlete.showInfo();
        }
    }

    void showCoaches() {
        std::cout << "=== ТРЕНЕРИ ===" << std::endl;
        for (Coach& coach : coaches) {
            coach.showInfo();
        }
    }

    void showInfo() override {
        std::cout << std::endl << "=== ЗАЛ ДЗЮДО ===" << std::endl;
        std::cout << "Назва: " << name << std::endl;
        std::cout << "Місткість: " << capacity << std::endl;
        std::cout << "Спортсменів: " << athletes.size() << std::endl;
        std::cout << "Тренерів: " << coaches.size() << std::endl;
    }
};
