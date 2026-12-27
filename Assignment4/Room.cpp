#include "Room.h"
#include "Entity.h"
#include <iostream>

 Room::Room(int campfireHeal, int trainingCost, int monsterHealth, int monsterDamage)
    : m_campfireHeal(campfireHeal), m_campfireUsed(false),
      m_trainingCost(trainingCost), m_monster(nullptr)
{
  // A room only gets a monster when its health is above zero.
  if (monsterHealth > 0)
  {
    m_monster = new Entity("Monster", monsterHealth,monsterDamage);
  }
}

 Room::Room(const Room& other)
 : m_campfireHeal(other.m_campfireHeal), m_campfireUsed(other.m_campfireUsed), m_trainingCost(other.m_trainingCost), m_monster(nullptr)
 {
  // Copy the monster too, so the rooms do not share the same object.
  if (other.hasMonster())
  {
    m_monster = new Entity(*other.m_monster);
  }
 }

  Room& Room::operator=(const Room& other)
  {
     // We do not need to copy if this room is assigned to itself.
     if (this == &other)
     {
       return *this;
     }

    m_campfireHeal = other.m_campfireHeal;
    m_campfireUsed = other.m_campfireUsed;
    m_trainingCost = other.m_trainingCost;

     // Free the old monster and copy the monster from the other room.
     delete m_monster;
     m_monster = nullptr;

    if (other.hasMonster())
    {
      m_monster = new Entity(*other.m_monster);

    }
    return *this; 
}
 
// The room owns its monster, so delete it in the destructor.
Room::~Room()
{
    delete m_monster;
}
 
bool  Room::hasCampfire() const
{
  // There is a campfire only if it has heal points and was not used yet.
  return (!m_campfireUsed && m_campfireHeal > 0) ;
}

bool  Room::campfireBurnedOut() const
{
  // The campfire is gone after it was used.
  return (m_campfireUsed && m_campfireHeal > 0) ;
}

int Room::useCampfire()
{
  // Using the campfire once returns its heal value.
  if (hasCampfire())
  {
    m_campfireUsed = true;
    return m_campfireHeal;

  }
  return 0;
}

bool Room::hasTrainingSpot() const
{
  return m_trainingCost > 0;
}

int Room::getTrainingCost() const
{
  return hasTrainingSpot() ? m_trainingCost : 0;
}

bool Room::hasMonster() const
{
  return m_monster != nullptr;
}

Entity& Room::getMonster()
{
  return *m_monster;
}

const Entity& Room::getMonster() const
{
  return *m_monster;
}

void Room::removeMonster()
{
  // Delete the monster so the room is empty after it is defeated.
  delete m_monster;
  m_monster = nullptr;
}

std::ostream& operator<<(std::ostream& os, const Room& room)
{
  if (room.hasCampfire())
  {
    os << "There is a campfire that heals " << room.m_campfireHeal << " health\n";
  }
  else if (room.campfireBurnedOut())
  {
    os << "The campfire has burned out\n";
  }

  if (room.hasTrainingSpot())
  {
    os << "There is a training spot that costs " << room.getTrainingCost()
       << " health per damage point\n";
  }

  if (!room.hasMonster() && !room.hasCampfire() && !room.campfireBurnedOut() && !room.hasTrainingSpot())
  {
    os << "The room is empty\n";
  }

  return os;
}


