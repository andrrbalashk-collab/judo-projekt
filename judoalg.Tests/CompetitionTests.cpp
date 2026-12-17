#include <vector>
#include "CppUnitTest.h"
#include "Athlete.h"
#include "Competition.h"
#include "FakeRandomGenerator.h"
#include "JudoGym.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace judoalgTests {
    TEST_CLASS(CompetitionTests) {
    public:
        TEST_METHOD(IpponByAthleteMeansAthleteWins) {
            FakeRandomGenerator randomGenerator({ 1, 10 });
            Competition competition = createCompetition(randomGenerator);
            Athlete athlete = createTrainedAthlete();

            Assert::IsTrue(competition.fight(athlete));
            Assert::AreEqual(IPPON_POINTS, athlete.getScore());
            Assert::AreEqual(0, competition.opponent.getScore());
        }

        TEST_METHOD(TwoWazaAriByOpponentMeansOpponentWins) {
            FakeRandomGenerator randomGenerator({ 112, 7, 112, 7 });
            Competition competition = createCompetition(randomGenerator);
            Athlete athlete = createTrainedAthlete();

            Assert::IsFalse(competition.fight(athlete));
            Assert::AreEqual(2 * WAZA_ARI_POINTS, competition.opponent.getScore());
            Assert::AreEqual(4, randomGenerator.getUsedCount());
        }

        TEST_METHOD(DrawGoesToGoldenScore) {
            std::vector<int> numbers;
            for (int attack = 0; attack < ATTACKS_PER_FIGHT; attack++) {
                numbers.push_back(1);
                numbers.push_back(1);
            }
            numbers.push_back(1);
            numbers.push_back(7);
            FakeRandomGenerator randomGenerator(numbers);
            Competition competition = createCompetition(randomGenerator);
            Athlete athlete = createTrainedAthlete();

            Assert::IsTrue(competition.fight(athlete));
            Assert::AreEqual(WAZA_ARI_POINTS, athlete.getScore());
            Assert::AreEqual(2 * ATTACKS_PER_FIGHT + 2, randomGenerator.getUsedCount());
        }

        TEST_METHOD(AthleteAttacksWhenNumberIsWithinHisSkill) {
            FakeRandomGenerator randomGenerator({ 62, 10 });
            Competition competition = createCompetition(randomGenerator);
            Athlete athlete = createTrainedAthlete();

            Assert::IsTrue(competition.fight(athlete));
        }

        TEST_METHOD(OpponentAttacksWhenNumberIsAboveAthleteSkill) {
            FakeRandomGenerator randomGenerator({ 63, 10 });
            Competition competition = createCompetition(randomGenerator);
            Athlete athlete = createTrainedAthlete();

            Assert::IsFalse(competition.fight(athlete));
            Assert::AreEqual(IPPON_POINTS, competition.opponent.getScore());
        }

        TEST_METHOD(PointsGoToGymAthleteNotToCopy) {
            FakeRandomGenerator randomGenerator({ 1, 10 });
            JudoGym gym("Клуб", 10);
            gym.addAthlete(Athlete("Андрій", 17, 60.0, "Коричневий"));
            Competition competition = createCompetition(randomGenerator);
            competition.addParticipant(gym.athletes[0]);

            competition.startFights();

            Assert::AreEqual(IPPON_POINTS, gym.athletes[0].getScore());
        }

        TEST_METHOD(EveryParticipantFights) {
            FakeRandomGenerator randomGenerator({ 1, 10, 1, 10, 1, 10 });
            JudoGym gym("Клуб", 10);
            gym.addAthlete(Athlete("Андрій", 17, 60.0, "Коричневий"));
            gym.addAthlete(Athlete("Давид", 17, 73.0, "Білий"));
            gym.addAthlete(Athlete("Антон", 17, 64.0, "Жовтий"));
            Competition competition = createCompetition(randomGenerator);
            for (Athlete& athlete : gym.athletes) {
                competition.addParticipant(athlete);
            }

            competition.startFights();

            Assert::AreEqual(6, randomGenerator.getUsedCount());
            for (Athlete& athlete : gym.athletes) {
                Assert::AreEqual(IPPON_POINTS, athlete.getScore());
            }
        }

        TEST_METHOD(NoParticipantsMeansNoFights) {
            FakeRandomGenerator randomGenerator({ 1, 10 });
            Competition competition = createCompetition(randomGenerator);

            competition.startFights();

            Assert::AreEqual(0, randomGenerator.getUsedCount());
            Assert::AreEqual(0, competition.opponent.getScore());
        }

        TEST_METHOD(FightEndsWhenNumbersRunOut) {
            FakeRandomGenerator randomGenerator({});
            Competition competition = createCompetition(randomGenerator);
            Athlete athlete = createTrainedAthlete();

            Assert::IsFalse(competition.fight(athlete));
        }

    private:
        Competition createCompetition(IRandomGenerator& randomGenerator) {
            return Competition("Тест", "Вінниця", Opponent("Максим", 18, 63.5, "Синій"),
                               Referee("Олег", 12), Secondant("Роман"), Tatami(), randomGenerator);
        }

        Athlete createTrainedAthlete() {
            Athlete athlete("Андрій", 17, 60.0, "Коричневий");
            athlete.train();
            return athlete;
        }
    };
}
