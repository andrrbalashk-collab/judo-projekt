#include "CppUnitTest.h"
#include "JudoRules.h"
#include "Tatami.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace judoalgTests {
    TEST_CLASS(RulesTests) {
    public:
        TEST_METHOD(BeltLevelsGoFromWhiteToBlack) {
            Assert::AreEqual(1, getBeltLevel("Білий"));
            Assert::AreEqual(2, getBeltLevel("Жовтий"));
            Assert::AreEqual(3, getBeltLevel("Помаранчевий"));
            Assert::AreEqual(4, getBeltLevel("Зелений"));
            Assert::AreEqual(5, getBeltLevel("Синій"));
            Assert::AreEqual(6, getBeltLevel("Коричневий"));
            Assert::AreEqual(7, getBeltLevel("Чорний"));
        }

        TEST_METHOD(UnknownBeltCountsAsWhite) {
            Assert::AreEqual(1, getBeltLevel("Рожевий"));
            Assert::AreEqual(1, getBeltLevel(""));
        }

        TEST_METHOD(IpponIsWorthMoreThanWazaAri) {
            Assert::IsTrue(IPPON_POINTS > WAZA_ARI_POINTS);
            Assert::IsTrue(2 * WAZA_ARI_POINTS >= IPPON_POINTS);
        }
    };

    TEST_CLASS(TatamiTests) {
    public:
        TEST_METHOD(AreaIsLengthTimesWidth) {
            Tatami tatami(10.0, 10.0, "Відмінний");
            Assert::AreEqual(100.0, tatami.getArea());
        }

        TEST_METHOD(DefaultTatamiIsEightByEight) {
            Tatami tatami;
            Assert::AreEqual(64.0, tatami.getArea());
            Assert::AreEqual(std::string("Добрий"), tatami.condition);
        }
    };
}
