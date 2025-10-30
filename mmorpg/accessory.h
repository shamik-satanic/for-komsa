#ifndef MMORPG_ACCESSORY_H
#define MMORPG_ACCESSORY_H

#include <string>
#include <iostream>


enum class AccessoryType {
    Healerstaff,
    Meleebonus,
    Rangedbonus,
    Tankspikes,
    Luckysharm
};

struct AccessoryStats {
    int healthBonus;
    int armorBonus;
    int damageBonus;
    int accuracyBonus;
    int luckBonus;
    int masteryBonus;
    int speedBonus;
    int specialPower;

    AccessoryStats(
            int h = 0,
            int a = 0,
            int db = 0,
            int ac = 0,
            int l = 0,
            int m = 0,
            int spd = 0,
            int spec = 0
    ) : healthBonus(h), armorBonus(a), damageBonus(db), accuracyBonus(ac),
        luckBonus(l), masteryBonus(m), speedBonus(spd),
        specialPower(spec) {}
};

class Accessory {
private:
    std::string name;
    AccessoryType type;
    AccessoryStats stats;

public:
    Accessory(std::string n, AccessoryType t, const AccessoryStats &s)
            : name(n), type(t), stats(s) {}

    std::string getName() const { return name; }
    AccessoryType getType() const { return type; }
    AccessoryStats getStats() const { return stats; }

    std::string getTypeName() const {
        switch (type) {
            case AccessoryType::Healerstaff: return "Healer's Staff";
            case AccessoryType::Meleebonus: return "Poison Oil / Speed Gloves";
            case AccessoryType::Rangedbonus:  return "Fire/Poison Accessory";
            case AccessoryType::Tankspikes:  return "Protector's Spikes";
            case AccessoryType::Luckysharm:  return "Amulet of good luck";
            default: return "Unknown accessory";
        }
    }

    void showInfo() const {
        std::cout << getTypeName() << " \"" << name << "\"\n";
        std::cout << "  Health: " << stats.healthBonus
                  << ", Armor: " << stats.armorBonus
                  << ", Accuracy: " << stats.accuracyBonus
                  << ", Luck: " << stats.luckBonus
                  << ", Mastery: " << stats.masteryBonus
                  << ", Speed: " << stats.speedBonus << "\n";
        if (stats.specialPower > 0)
            std::cout << " Special Power : " << stats.specialPower << "\n";
    }

};
#endif //MMORPG_ACCESSORY_H
