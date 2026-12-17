#include "CppUnitTest.h"
#include "Athlete.h"
#include "Coach.h"
#include "JudoGym.h"
#include "Training.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace judoalgTests {
    TEST_CLASS(JudoGymTests) {
    public:
        TEST_METHOD(NewGymIsEmpty) {
            JudoGym gym("Клуб", 10);
            Assert::AreEqual(0, gym.getAthleteCount());
        }

        TEST_METHOD(AddAthleteStopsAtCapacity) {
            JudoGym gym("Клуб", 2);
            gym.addAthlete(Athlete("Андрій", 17, 60.0, "Коричневий"));
            gym.addAthlete(Athlete("Давид", 17, 73.0, "Білий"));
            gym.addAthlete(Athlete("Антон", 17, 64.0, "Жовтий"));
            Assert::AreEqual(2, gym.getAthleteCount());
            Assert::AreEqual(std::string("Давид"), gym.athletes[1].name);
        }

        TEST_METHOD(TrainAllAthletesTrainsEveryone) {
            JudoGym gym("Клуб", 10);
            gym.addAthlete(Athlete("Андрій", 17, 60.0, "Коричневий"));
            gym.addAthlete(Athlete("Давид", 17, 73.0, "Білий"));
            gym.trainAllAthletes();
            for (Athlete& athlete : gym.athletes) {
                Assert::AreEqual(1, athlete.trainingCount);
            }
        }

        TEST_METHOD(ConductTrainingCountsForAthletesAndCoaches) {
            JudoGym gym("Клуб", 10);
            gym.addAthlete(Athlete("Андрій", 17, 60.0, "Коричневий"));
            gym.addCoach(Coach("Влад", 16));
            Training training("Тренування з дзюдо", 90);
            gym.conductTraining(training);
            Assert::AreEqual(1, gym.athletes[0].trainingCount);
            Assert::AreEqual(1, gym.coaches[0].trainingCount);
            Assert::AreEqual(1, training.athleteCount);
        }
    };
}
