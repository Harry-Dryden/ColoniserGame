#ifndef GOOD_H
#define GOOD_H

#include <string>

class Good{
    private:
    std::string name;
    int value;
    int rarity;
    float food;

    public:
    Good(std::string n, int v, int r, float f);
    std::string getName();
    int getValue();
    float getFood();
};

#endif