#pragma once
#include <random>
#include "IRandomGenerator.h"

class RandomGenerator : public IRandomGenerator {
public:
    int next(int min, int max) override {
        std::uniform_int_distribution<int> distribution(min, max);
        return distribution(generator);
    }

private:
    std::mt19937 generator{ std::random_device{}() };
};
