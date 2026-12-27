#ifndef ROOM_H_
#define ROOM_H_
#include <iostream>
#include "Entity.h"

class Room
{
private:
    int m_campfireHeal;
    bool m_campfireUsed;
    int m_trainingCost;
    Entity* m_monster;

public:
    // An empty room has no campfire, training spot, or monster.
    Room() : m_campfireHeal(0), m_campfireUsed(false), m_trainingCost(0), m_monster(nullptr) {} ;
    Room(int campfireHeal, int trainingCost, int monsterHealth, int monsterDamage);

    Room(const Room& other);
    Room& operator=(const Room& other);
    ~Room();

    bool hasCampfire() const;
    bool campfireBurnedOut() const;
    int useCampfire();

    bool hasTrainingSpot() const;
    int getTrainingCost() const;

    bool hasMonster() const;
    Entity& getMonster();
    const Entity& getMonster() const;
    void removeMonster();

    friend std::ostream& operator<<(std::ostream& os, const Room& room);
};

#endif
