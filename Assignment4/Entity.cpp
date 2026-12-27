#include "Entity.h"
#include <iostream>

Entity::Entity(std::string name,int maxHealth,int demage)
:m_name(name), m_maxHealth(maxHealth), m_currHealth(maxHealth), m_damage(demage)
{
}

const std::string& Entity::getName() const
{
    return m_name;
}

int Entity::getMaxHealth() const
{
    return m_maxHealth;
}

int Entity::getCurrHealth() const
{
    return m_currHealth;
}

int Entity::getDamage() const
{
    return m_damage;
}

 bool Entity::isAlive() const
 {
  bool isalive =  (m_currHealth > 0) ? true : false;
  return isalive;
 }

 Entity& Entity::operator+=(int addHealth)
 {
     // Health should not go above the entity's max health.
    int newHealth =  m_currHealth + addHealth;
    newHealth >m_maxHealth ? m_currHealth = m_maxHealth : m_currHealth += addHealth;
      return *this;

 }

 Entity& Entity::operator-=(int subhealth)
 {
    // Health cannot go below zero.
    int newHealth =  m_currHealth - subhealth;
    newHealth <0 ? m_currHealth = 0 : m_currHealth -= subhealth;
      return *this;
 }

Entity& Entity::operator-=( const Entity& other)
{
    // Taking damage from another entity uses its damage value.
    *this -= other.getDamage();
     return *this;

}
Entity& Entity::operator++()
{
    // Prefix increment increases the damage and returns this entity.
    m_damage += 1;
    return *this;

}
Entity Entity::operator++(int)
{
    // Postfix increment returns the old value before increasing damage.
    Entity copy = *this;
    m_damage += 1;
    return copy;

}
bool Entity::operator==(const Entity& other) const
{
    // Entities are compared by their health times their damage.
    int myMul = m_currHealth*m_damage;
    int otherMul = other.getCurrHealth()*other.getDamage();
    return myMul == otherMul;
}
bool Entity::operator<(const Entity& other) const
{
    // Compare the result of health times damage.
    int myMul = m_currHealth*m_damage;
    int otherMul = other.getCurrHealth()*other.getDamage();
    return myMul < otherMul;
}
bool Entity::operator>(const Entity& other) const
{
    // Compare the result of health times damage.
    int myMul = m_currHealth*m_damage;
    int otherMul = other.getCurrHealth()*other.getDamage();
    return myMul > otherMul;
}

std::ostream& operator<<(std::ostream& os, const Entity& e)
{
    os << e.getName() << " (" << e.getCurrHealth() <<'/' << e.getMaxHealth() <<  ") " << "- " << e.getDamage();
    return os;
}
