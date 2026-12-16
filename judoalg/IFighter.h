#pragma once
#include <string>

class IFighter {
public:
    virtual ~IFighter() = default;

    virtual std::string getName() = 0;
    virtual std::string getBelt() = 0;

    virtual int getSkill() = 0;

    virtual int getScore() = 0;
    virtual void addPoints(int points) = 0;
};
