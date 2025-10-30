#ifndef MMORPG_WEAPON_H
#define MMORPG_WEAPON_H

#include <string>
#include <iostream>

enum class WeaponType {
    Grimoire,

    Bow,
    Crossbow,
    Shuriken,

    Greatsword,
    Katana,
    Fist,
    Nunchaku,

    Shield
};

struct WeaponStats {
    int damage;
    int attackSpeed;
    int magicPower;
    int defenseBonus;

    WeaponStats(
            int dmg = 0,
            int speed = 0,
            int magic = 0,
            int def = 0
    ) : damage(dmg), attackSpeed(speed),
        magicPower(magic), defenseBonus(def) {}
};

class Weapon {
private:
    std::string name;
    WeaponType type;
    WeaponStats stats;

public:
    Weapon(std::string n, WeaponType t, const WeaponStats &s)
            : name(n), type(t), stats(s) {}

    std::string getName() const { return name; }
    WeaponType getType() const { return type; }
    WeaponStats getStats() const { return stats; }

    std::string getTypeName() const {
        switch (type) {
            case WeaponType::Grimoire: return "grimoire";
            case WeaponType::Bow: return "bow";
            case WeaponType::Crossbow: return "crossbow";
            case WeaponType::Shuriken: return "shuriken";
            case WeaponType::Greatsword: return "greatsword";
            case WeaponType::Katana: return "katana";
            case WeaponType::Fist: return "fist";
            case WeaponType::Nunchaku: return "nunchaku";
            case WeaponType::Shield: return "shield";
            default: return "unknown weapon";
        }
    }

    void showInfo() const {
        std::cout << getTypeName() << " \"" << name << "\"\n";
        std::cout << "  Damage: " << stats.damage
                  << ", Attack Speed: " << stats.attackSpeed;
        if (stats.magicPower > 0)
            std::cout << ", Magic: +" << stats.magicPower;
        if (stats.defenseBonus > 0)
            std::cout << ", Defense: +" << stats.defenseBonus;
        std::cout << "\n";
    }
};


#endif //MMORPG_WEAPON_H
