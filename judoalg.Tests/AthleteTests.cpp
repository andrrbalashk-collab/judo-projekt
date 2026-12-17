#include "CppUnitTest.h"
#include "Athlete.h"
#include "Opponent.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace judoalgTests {
    TEST_CLASS(AthleteTests) {
    public:
        TEST_METHOD(NewAthleteHasNoTrainingsAndNoPoints) {
            Athlete athlete("Андрій", 17, 60.0, "Коричневий");
            Assert::AreEqual(0, athlete.trainingCount);
            Assert::AreEqual(0, athlete.getScore());
        }

        TEST_METHOD(TrainIncreasesTrainingCount) {
            Athlete athlete("Андрій", 17, 60.0, "Коричневий");
            athlete.train();
            athlete.train();
            Assert::AreEqual(2, athlete.trainingCount);
        }

        TEST_METHOD(AddPointsAddsPositivePoints) {
            Athlete athlete("Андрій", 17, 60.0, "Коричневий");
            athlete.addPoints(5);
            athlete.addPoints(7);
            Assert::AreEqual(12, athlete.getScore());
        }

        TEST_METHOD(AddPointsIgnoresNegativeAndZero) {
            Athlete athlete("Андрій", 17, 60.0, "Коричневий");
            athlete.addPoints(-3);
            athlete.addPoints(0);
            Assert::AreEqual(0, athlete.getScore());
        }

        TEST_METHOD(SkillDependsOnBeltAndTrainings) {
            Athlete athlete("Андрій", 17, 60.0, "Коричневий");
            Assert::AreEqual(60, athlete.getSkill());
            athlete.train();
            Assert::AreEqual(62, athlete.getSkill());
        }

        TEST_METHOD(AthleteWorksThroughFighterInterface) {
            Athlete athlete("Андрій", 17, 60.0, "Коричневий");
            IFighter& fighter = athlete;
            Assert::AreEqual(std::string("Андрій"), fighter.getName());
            Assert::AreEqual(std::string("Коричневий"), fighter.getBelt());
        }
    };

    TEST_CLASS(OpponentTests) {
    public:
        TEST_METHOD(SkillDependsOnBelt) {
            Opponent opponent("Максим", 18, 63.5, "Синій");
            Assert::AreEqual(50, opponent.getSkill());
        }

        TEST_METHOD(AddPointsIgnoresNegative) {
            Opponent opponent("Максим", 18, 63.5, "Синій");
            opponent.addPoints(10);
            opponent.addPoints(-5);
            Assert::AreEqual(10, opponent.getScore());
        }
    };
}
