#pragma once

class IRandomGenerator {
public:
    virtual ~IRandomGenerator() = default;

    virtual int next(int min, int max) = 0;
};
