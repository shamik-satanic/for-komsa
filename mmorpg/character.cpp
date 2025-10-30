#include "character.h"
#include "weapon.h"
#include "accessory.h"
#include "equipment.h"

#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <set>


Character::Character(std::string n, CharacterClass c, const Attributes& attr, const Weapon& w, const Accessory& acc)
        : name(n), charClass(c), baseAttributes(attr), weapon(w), accessory(acc) {
    equipment.reserve(5);
};

void Character::addItem(const Item& item) {
    if (equipment.size() < 5)
        equipment.push_back(item);
}

std::string Character::getClassName() const {
    switch (charClass) {
        case CharacterClass::defender: return "Defender";
        case CharacterClass::healer: return "Healer";
        case CharacterClass::meleefighter: return "MeleeFighter";
        case CharacterClass::rangedfighter: return "RangedFighter";
        default: return "Неизвестно";
    }
}
Weapon Character::getWeapon() const {
    return weapon;
}


double calculateDamage(const Character& ch);

void Character::showInfo() const {
    std::cout << "\n===========================\n";
    std::cout << "Name: " << name << "\nClass: " << getClassName() << "\n";
    std::cout << "Characteristics: Health=" << baseAttributes.health
              << ", Strength=" << baseAttributes.strength
                  << ", Intellect=" << baseAttributes.intellect
              << ", Agility=" << baseAttributes.agility
              << ", Accuracy=" << baseAttributes.accuracy
              << ", Luck=" << baseAttributes.luck
              << ", Mastery=" << baseAttributes.mastery << "\n";

    std::cout << "\nWeapon:\n";
    weapon.showInfo();

    std::cout << "\n:Accessory\n";
    accessory.showInfo();

    std::cout << "\nEquipment (" << equipment.size() << " items):\n";
    for (const auto& item : equipment)
        item.showInfo();

    std::cout << "\n>>> Damage: " << std::fixed << std::setprecision(2)
              << calculateDamage(*this) << "\n";
}






Item generateRandomItem(ItemType type) {
    static const std::string rarity[] = {"Iron", "Sandy", "Cursed", "Legendary", "Ancient"};
    static const int rarityMultiplier[] = {1, 2, 3, 4};

    int r = rand() % 4;
    std::string name = rarity[r] + " ";

    switch (type) {
        case ItemType::Helmet: name += "helmet"; break;
        case ItemType::Armor: name += "armor"; break;
        case ItemType::Pants: name += "pants"; break;
        case ItemType::Boots: name += "boots"; break;
    }

    int m = rarityMultiplier[r];

    ItemStats stats(
            rand() % 10 * m,
            rand() % 8 * m,
            rand() % 5 * m,
            rand() % 5 * m,
            rand() % 5 * m,
            rand() % 3 * m,
            rand() % 3 * m,
            rand() % 3 * m
    );

    return Item(name, type, stats);
}



Weapon generateWeaponForClass(CharacterClass c) {
    int dmg = 0, crit = 0, spd = 0, magic = 0, def = 0;
    std::string name;

    switch (c) {
        case CharacterClass::healer:
            name = "Sacred Grimoire";
            dmg = rand() % 5 + 5;
            magic = rand() % 15 + 10;
            crit = rand() % 6 + 3;
            spd  = rand() % 5 + 3;
            break;

        case CharacterClass::rangedfighter:
            name = "Fiery Bow";
            dmg = rand() % 10 + 10;
            crit = rand() % 10 + 5;
            spd  = rand() % 6 + 5;
            break;

        case CharacterClass::meleefighter:
            name = "Katana of Fury";
            dmg = rand() % 15 + 10;
            crit = rand() % 8 + 4;
            spd  = rand() % 5 + 4;
            break;

        case CharacterClass::defender:
            name = "Stone Mountain Shield";
            dmg = rand() % 4 + 3;
            def = rand() % 10 + 8;
            break;
    }

    return Weapon(name, WeaponType::Katana, WeaponStats(dmg, spd, magic, def));
}



Accessory generateAccessoryForClass(CharacterClass c) {
    switch (c) {
        case CharacterClass::healer:
            return Accessory(
                    "Staff of Light",
                    AccessoryType::Healerstaff,
                    AccessoryStats(rand() % 8, 0, rand() % 4, rand() % 5 + 2, rand() % 10 + 5, 0, rand() % 10 + 5)
            );

        case CharacterClass::meleefighter:
            return Accessory(
                    "Gloves of Swiftness",
                    AccessoryType::Meleebonus,
                    AccessoryStats(0, 0, rand() % 5, rand() % 4, rand() % 10 + 5, rand() % 5 + 3, 0)
            );

        case CharacterClass::rangedfighter:
            return Accessory(
                    "Amulet of Fire",
                    AccessoryType::Rangedbonus,
                    AccessoryStats(0, 0, rand() % 6 + 3, rand() % 6 + 2, rand() % 8 + 3, rand() % 3 + 1, rand() % 10 + 5)
            );

        case CharacterClass::defender:
            return Accessory(
                    "Steel Spikes",
                    AccessoryType::Tankspikes,
                    AccessoryStats(rand() % 15 + 10, rand() % 10 + 5, 0, 0, 0, 0, rand() % 8 + 2)
            );

        default:
            return Accessory(
                    "Amulet of Good Luck",
                    AccessoryType::Luckysharm,
                    AccessoryStats(0, 0, 0, rand() % 15 + 5, 0, 0, 0)
            );
    }
}






double calculateDamage(const Character& ch) {
    Weapon weapon = ch.getWeapon();
    WeaponStats ws = weapon.getStats();
    int baseDamage = ws.damage;

    double mainStat = 0;
    switch (ch.getClass()) {
        case CharacterClass::defender:     mainStat = ch.baseAttributes.health * 0.2; break;
        case CharacterClass::healer:       mainStat = ch.baseAttributes.intellect * 0.8; break;
        case CharacterClass::meleefighter: mainStat = (ch.baseAttributes.strength + ch.baseAttributes.agility) * 0.6; break;
        case CharacterClass::rangedfighter:mainStat = ch.baseAttributes.intellect * 0.7 + ch.baseAttributes.accuracy * 0.3; break;
    }

    double critBonus = ch.baseAttributes.luck * 0.02;
    double masteryBonus = ch.baseAttributes.mastery * 0.03;
    double totalDamage = (baseDamage + mainStat) * (1.0 + critBonus + masteryBonus);

    return totalDamage;
}




//void demoCharacter() {
//    srand(static_cast<unsigned>(time(nullptr)));
//
//
//    Attributes stats(120, 20, 18, 10, 15, 8, 6, 5);
//    Character hero("Shamil", CharacterClass::rangedfighter, stats,
//                   generateWeaponForClass(CharacterClass::rangedfighter),
//                   generateAccessoryForClass(CharacterClass::rangedfighter));
//
//    hero.addItem(generateRandomItem(ItemType::Helmet));
//    hero.addItem(generateRandomItem(ItemType::Armor));
//    hero.addItem(generateRandomItem(ItemType::Pants));
//    hero.addItem(generateRandomItem(ItemType::Boots));
//
//    hero.showInfo();
//}

void generateRandomCharacter() {

    CharacterClass randomClass = static_cast<CharacterClass>(rand() % 4);
    std::string namePool[] = {"Sam", "Shamil", "Rue", "sir Zen", "Torin", "Lina", "Beastmaster"};
    std::string name = namePool[rand() % 7];

    Attributes attr(
            rand() % 150 + 100,
            rand() % 20 + 10,
            rand() % 20 + 10,
            rand() % 20 + 10,
            rand() % 10 + 5,
            rand() % 10 + 5,
            rand() % 10 + 5,
            rand() % 10 + 5
    );

    Weapon w = generateWeaponForClass(randomClass);
    Accessory a = generateAccessoryForClass(randomClass);
    Character randomHero(name, randomClass, attr, w, a);

    std::set<ItemType> usedSlots;
    int equipmentCount = rand() % 3 + 2;

    while ((int)usedSlots.size() < equipmentCount) {
        ItemType t = static_cast<ItemType>(rand() % 4);
        if (usedSlots.count(t) == 0) {
            usedSlots.insert(t);
            randomHero.addItem(generateRandomItem(t));
        }
    }


    randomHero.showInfo();
}
