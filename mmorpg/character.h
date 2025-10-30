#ifndef MMORPG_CHARACTER_H
#define MMORPG_CHARACTER_H

#include <string>
#include <vector>
#include <iostream>
#include "equipment.h"
#include "weapon.h"
#include "accessory.h"

enum class CharacterClass {
    defender,
    healer,
    meleefighter,
    rangedfighter
};

struct Attributes {
    int health;
    int armor;
    int strength;
    int intellect;
    int agility;
    int accuracy;
    int luck;
    int mastery;

    Attributes(
            int h = 100,
            int a = 0,
            int s = 10,
            int i = 10,
            int ag = 10,
            int ac = 1,
            int l = 0,
            int m = 0
    ) : health(h), armor(a), strength(s), intellect(i),
        agility(ag), accuracy(ac), luck(l), mastery(m) {}
};


class Character {
public:
    std::string name;
    CharacterClass charClass;
    Attributes baseAttributes;
    std::vector<Item> equipment;
    Weapon weapon;
    Accessory accessory;

public:
    Character(std::string n, CharacterClass c, const Attributes& attr, const Weapon& w, const Accessory& acc);

    void addItem(const Item& item);
    void showInfo() const;

    CharacterClass getClass() const { return charClass; }
    std::string getClassName() const;
    Weapon getWeapon() const;

};


#endif //MMORPG_CHARACTER_H
