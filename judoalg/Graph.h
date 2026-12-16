#pragma once
#include <climits>
#include <iostream>
#include <string>
#include <vector>
#include "IPrintable.h"

struct Road {
    int to;
    int distance;
};

struct Route {
    bool found = false;
    int distance = 0;
    std::vector<std::string> cities;
};

class Graph : public IPrintable {
public:
    void addCity(const std::string& city) {
        if (findCity(city) == -1) {
            cities.push_back(city);
            roads.push_back({});
        }
    }

    void addRoad(const std::string& from, const std::string& to, int distance) {
        if (distance <= 0) {
            std::cout << "Відстань між містами має бути більшою за нуль." << std::endl;
            return;
        }
        addCity(from);
        addCity(to);
        int fromIndex = findCity(from);
        int toIndex = findCity(to);
        roads[fromIndex].push_back({ toIndex, distance });
        roads[toIndex].push_back({ fromIndex, distance });
    }

    int getCityCount() {
        return static_cast<int>(cities.size());
    }

    Route findShortestRoute(const std::string& from, const std::string& to) {
        Route route;
        int start = findCity(from);
        int finish = findCity(to);
        if (start == -1 || finish == -1) {
            return route;
        }

        int count = getCityCount();
        std::vector<int> distances(count, INT_MAX);
        std::vector<int> previous(count, -1);
        std::vector<bool> visited(count, false);
        distances[start] = 0;

        for (int step = 0; step < count; step++) {
            int current = -1;
            for (int i = 0; i < count; i++) {
                if (!visited[i] && distances[i] != INT_MAX &&
                    (current == -1 || distances[i] < distances[current])) {
                    current = i;
                }
            }
            if (current == -1) {
                break;
            }
            visited[current] = true;

            for (Road& road : roads[current]) {
                int newDistance = distances[current] + road.distance;
                if (newDistance < distances[road.to]) {
                    distances[road.to] = newDistance;
                    previous[road.to] = current;
                }
            }
        }

        if (distances[finish] == INT_MAX) {
            return route;
        }

        route.found = true;
        route.distance = distances[finish];
        for (int city = finish; city != -1; city = previous[city]) {
            route.cities.insert(route.cities.begin(), cities[city]);
        }
        return route;
    }

    void showRoute(const std::string& from, const std::string& to) {
        Route route = findShortestRoute(from, to);
        if (!route.found) {
            std::cout << "Маршрут " << from << " - " << to << " не знайдено." << std::endl;
            return;
        }
        std::cout << "Найкоротший маршрут: ";
        for (size_t i = 0; i < route.cities.size(); i++) {
            if (i > 0) {
                std::cout << " -> ";
            }
            std::cout << route.cities[i];
        }
        std::cout << std::endl << "Відстань: " << route.distance << " км" << std::endl;
    }

    void showInfo() override {
        std::cout << std::endl << "=== КАРТА ДОРІГ ===" << std::endl;
        for (int i = 0; i < getCityCount(); i++) {
            std::cout << cities[i] << ": ";
            for (size_t j = 0; j < roads[i].size(); j++) {
                if (j > 0) {
                    std::cout << ", ";
                }
                std::cout << cities[roads[i][j].to] << " (" << roads[i][j].distance << " км)";
            }
            std::cout << std::endl;
        }
    }

private:
    std::vector<std::string> cities;
    std::vector<std::vector<Road>> roads;

    int findCity(const std::string& city) {
        for (int i = 0; i < getCityCount(); i++) {
            if (cities[i] == city) {
                return i;
            }
        }
        return -1;
    }
};
