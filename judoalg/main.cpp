#include <vector>
#include "Athlete.h"
#include "Coach.h"
#include "Competition.h"
#include "JudoGym.h"
#include "Opponent.h"
#include "RandomGenerator.h"
#include "Referee.h"
#include "Secondant.h"
#include "Tatami.h"
#include "Training.h"

#define NOMINMAX
#include <windows.h>

int main() {

    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    JudoGym gym("Спортивний Клуб Дзюдо", 10);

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

    Opponent opponent("Максим", 18, 63.5, "Синій");
    Referee referee("Олег", 12);
    Secondant secondant("Роман");
    Tatami tatami(10.0, 10.0, "Відмінний");
    RandomGenerator randomGenerator;

    Competition competition("Чемпіонат України з дзюдо", "Вінниця",
                            opponent, referee, secondant, tatami, randomGenerator);

    for (Athlete& athlete : gym.athletes) {
        competition.addParticipant(athlete);
    }

    competition.showInfo();
    competition.startFights();

    return 0;
}
