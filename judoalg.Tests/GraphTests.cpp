#include <string>
#include <vector>
#include "CppUnitTest.h"
#include "Graph.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace judoalgTests {
    TEST_CLASS(GraphTests) {
    public:
        TEST_METHOD(CitiesAreNotDuplicated) {
            Graph roadMap = createRoadMap();
            Assert::AreEqual(7, roadMap.getCityCount());
        }

        TEST_METHOD(ShortestRouteFromKyivToVinnytsia) {
            Graph roadMap = createRoadMap();
            Route route = roadMap.findShortestRoute("Київ", "Вінниця");

            Assert::IsTrue(route.found);
            Assert::AreEqual(265, route.distance);
            Assert::IsTrue(route.cities == std::vector<std::string>{ "Київ", "Житомир", "Вінниця" });
        }

        TEST_METHOD(RoadsWorkBothWays) {
            Graph roadMap = createRoadMap();
            Route route = roadMap.findShortestRoute("Вінниця", "Київ");

            Assert::IsTrue(route.found);
            Assert::AreEqual(265, route.distance);
        }

        TEST_METHOD(ShortestRouteCanGoThroughSeveralCities) {
            Graph roadMap = createRoadMap();
            Route route = roadMap.findShortestRoute("Черкаси", "Хмельницький");

            Assert::AreEqual(470, route.distance);
            Assert::IsTrue(route.cities ==
                std::vector<std::string>{ "Черкаси", "Умань", "Вінниця", "Хмельницький" });
        }

        TEST_METHOD(SameCityMeansZeroDistance) {
            Graph roadMap = createRoadMap();
            Route route = roadMap.findShortestRoute("Умань", "Умань");

            Assert::IsTrue(route.found);
            Assert::AreEqual(0, route.distance);
            Assert::AreEqual(static_cast<size_t>(1), route.cities.size());
        }

        TEST_METHOD(UnknownCityMeansNoRoute) {
            Graph roadMap = createRoadMap();
            Assert::IsFalse(roadMap.findShortestRoute("Київ", "Львів").found);
        }

        TEST_METHOD(IsolatedCityMeansNoRoute) {
            Graph roadMap = createRoadMap();
            roadMap.addCity("Одеса");
            Assert::IsFalse(roadMap.findShortestRoute("Київ", "Одеса").found);
        }

        TEST_METHOD(NonPositiveDistanceIsRejected) {
            Graph roadMap = createRoadMap();
            roadMap.addRoad("Київ", "Ніжин", -5);
            roadMap.addRoad("Київ", "Ніжин", 0);
            Assert::AreEqual(7, roadMap.getCityCount());
        }

    private:
        Graph createRoadMap() {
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
            return roadMap;
        }
    };
}
