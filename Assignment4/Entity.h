#ifndef ENTITY_H_
#define ENTITY_H_
#include <string>
#include <iostream>
class Entity
{
private:
    const std::string m_name;
    const int m_maxHealth;
    int m_currHealth;
    int m_damage;

public:
    // The constructor sets the current health to the starting max health.
    Entity(std::string name,int maxHealth,int demage);

    const std::string& getName() const;
    int getMaxHealth() const;
    int getCurrHealth() const;
    int getDamage() const;
    bool isAlive() const;
    Entity& operator+=(int addHealth);
    Entity& operator-=(int theOpositOfAddHealth);
    Entity& operator-=( const Entity& other);
    Entity& operator++();
    Entity operator++(int);
    bool operator==(const Entity& other) const;
    bool operator<(const Entity& other) const;
    bool operator>(const Entity& other) const;


};

std::ostream& operator<<(std::ostream& os, const Entity& e);


#endif
