#include <string>
#include "Dungeon.h"
#include <fstream>

Dungeon::~Dungeon()
{
  // The dungeon owns the array of rooms.
  delete[] m_rooms;
}

void Dungeon::load(const std::string& path)
{
  std::ifstream file(path);
  int campfireHeal;
  int trainingCost;
  int monsterHealth;
  int monsterDemage;

  file >> m_size;
  // Delete the old rooms in case a dungeon was loaded before.
  delete[] m_rooms;
  m_rooms = new Room[m_size];
  m_current = 0;

  for (int i = 0; i < m_size; i++)
  {
    file >> campfireHeal >> trainingCost >> monsterHealth >> monsterDemage;
    (*this)[i] = Room(campfireHeal, trainingCost, monsterHealth, monsterDemage);
  }
}
  
Room& Dungeon::operator[](int index)
{
  // Return the room at the given index.
  return m_rooms[index]; 
}

const Room& Dungeon::operator[](int index) const
{
    // Const version of the index operator.
    return m_rooms[index];
}

Room& Dungeon::currentRoom()
{
  return m_rooms[m_current];
}

const Room& Dungeon::currentRoom() const
{
  return m_rooms[m_current];

}

bool Dungeon::isLastRoom() const
{
  // Check if the player is in the last room.
  return (m_current == m_size-1);
}

void Dungeon::advance()
{
  // Move to the next room only if it exists.
  if(m_current < m_size-1)
    m_current++;
}

const Room& Dungeon::scout() const
{ 
    return (*this)[m_current + 1];
}

int Dungeon::getCurrent() const
{
  return m_current;
}



