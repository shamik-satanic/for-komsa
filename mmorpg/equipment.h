#ifndef MMORPG_EQUIPMENT_H
#define MMORPG_EQUIPMENT_H

#include <string>
#include <iostream>

enum class ItemType {
    Helmet,
    Armor,
    Pants,
    Boots,
    Accessory
};

struct ItemStats {
    int healthBonus;
    int armorBonus;
    int strengthBonus;
    int intellectBonus;
    int agilityBonus;
    int accuracyBonus;
    int luckBonus;
    int masteryBonus;

    ItemStats(
            int h = 0,
            int a = 0,
            int s = 0,
            int i = 0,
            int ag = 0,
            int ac = 0,
            int l = 0,
            int m = 0
    ) : healthBonus(h), armorBonus(a), strengthBonus(s),
        intellectBonus(i), agilityBonus(ag),
        accuracyBonus(ac), luckBonus(l), masteryBonus(m) {}
};

class Item {
private:
    std::string name;
    ItemType type;
    ItemStats stats;

public:
    Item(std::string n, ItemType t, const ItemStats &s)
            : name(n), type(t), stats(s) {}

    std::string getName() const { return name; }
    ItemType getType() const { return type; }
    ItemStats getStats() const { return stats; }

    std::string getTypeName() const {
        switch (type) {
            case ItemType::Helmet:
                return "helmet";
            case ItemType::Armor:
                return "armor";
            case ItemType::Pants:
                return "pants";
            case ItemType::Boots:
                return "boots";
            default:
                return "Неизвестно";
        }
    }

        void showInfo() const {
            std::cout << getTypeName() << " \"" << name << "\"\n";
            std::cout << "  Health: " << stats.healthBonus
                      << ", Armor: " << stats.armorBonus
                      << ", Strenght: " << stats.strengthBonus
                      << ", Intellect: " << stats.intellectBonus
                      << ", Agility: " << stats.agilityBonus
                      << "\n  Accuracy: " << stats.accuracyBonus
                      << ", Luck: " << stats.luckBonus
                      << ", Mastery: " << stats.masteryBonus << "\n";
        }
};

#endif //MMORPG_EQUIPMENT_H