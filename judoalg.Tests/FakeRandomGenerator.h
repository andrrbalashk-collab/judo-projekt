#pragma once
#include <vector>
#include "IRandomGenerator.h"

class FakeRandomGenerator : public IRandomGenerator {
public:
    FakeRandomGenerator(const std::vector<int>& numbers)
        : numbers(numbers) {
    }

    int next(int, int max) override {
        if (index < numbers.size()) {
            return numbers[index++];
        }
        return max;
    }

    int getUsedCount() {
        return static_cast<int>(index);
    }

private:
    std::vector<int> numbers;
    size_t index = 0;
};
