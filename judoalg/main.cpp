#include <iostream>
#include <string>
#include <vector>
#include "Athlete.h"
#include "Coach.h"
#include "Competition.h"
#include "Graph.h"
#include "JudoGym.h"
#include "Logger.h"
#include "Opponent.h"
#include "RandomGenerator.h"
#include "Referee.h"
#include "Secondant.h"
#include "Tatami.h"
#include "Training.h"
#include "WebServer.h"

#define NOMINMAX
#include <windows.h>

int main() {

    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    FileLogger logger("judo_log.txt");
    logger.info("Програму запущено.");

    JudoGym gym("Спортивний Клуб Дзюдо", 10);
    gym.setLogger(&logger);

    std::vector<Athlete> newAthletes = {
        Athlete("Андрій", 17, 60.0, "Коричневий"),
        Athlete("Давид", 17, 73.0, "Білий"),
        Athlete("Антон", 17, 64.0, "Жовтий"),
    };
    for (const Athlete& athlete : newAthletes) {
        gym.addAthlete(athlete);
    }

    gym.addCoach(Coach("Влад", 16));
    gym.showInfo();

    Training training("Тренування з дзюдо", 90);
    gym.conductTraining(training);

    gym.showAthletes();
    gym.showCoaches();

    Graph roadMap;
    roadMap.addRoad("Київ", "Житомир", 140);
    roadMap.addRoad("Київ", "Біла Церква", 85);
    roadMap.addRoad("Київ", "Черкаси", 190);
    roadMap.addRoad("Житомир", "Вінниця", 125);
    roadMap.addRoad("Житомир", "Хмельницький", 185);
    roadMap.addRoad("Біла Церква", "Вінниця", 195);
    roadMap.addRoad("Біла Церква", "Умань", 130);
    roadMap.addRoad("Умань", "Вінниця", 160);
    roadMap.addRoad("Черкаси", "Умань", 190);
    roadMap.addRoad("Вінниця", "Хмельницький", 120);
    roadMap.showInfo();

    std::string clubCity = "Київ";
    std::string competitionCity = "Вінниця";

    std::cout << std::endl << "=== МАРШРУТ НА ЗМАГАННЯ ===" << std::endl;
    std::cout << "Клуб їде з міста " << clubCity << " до міста " << competitionCity << "." << std::endl;
    roadMap.showRoute(clubCity, competitionCity);

    Opponent opponent("Максим", 18, 63.5, "Синій");
    Referee referee("Олег", 12);
    Secondant secondant("Роман");
    Tatami tatami(10.0, 10.0, "Відмінний");
    RandomGenerator randomGenerator;

    Competition competition("Чемпіонат України з дзюдо", competitionCity,
                            opponent, referee, secondant, tatami, randomGenerator);
    competition.setLogger(&logger);

    for (Athlete& athlete : gym.athletes) {
        competition.addParticipant(athlete);
    }

    competition.showInfo();
    competition.startFights();

    std::cout << std::endl << "Запустити веб-сервер? (1 - так, 0 - ні): ";
    int answer = 0;
    std::cin >> answer;
    if (answer == 1) {
        WebServer server(8080, &logger);
        server.run();
    }

    logger.info("Програму завершено.");
    return 0;
}
