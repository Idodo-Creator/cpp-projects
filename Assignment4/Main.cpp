#include "Dungeon.h"
#include "Entity.h"
#include <string>
#include <iostream>


void printMenu(const Entity& player)
{
  std::cout << player << std::endl;
  std::cout << "1. Look around" << std::endl;
  std::cout << "2. Rest at the campfire" << std::endl;
  std::cout << "3. Train" << std::endl;
  std::cout << "4. Fight the monster" << std::endl;
  std::cout << "5. Scout ahead" << std::endl;
  std::cout << "6. Move on" << std::endl;
}

void describeMonster(const Entity& player,const Entity& Monster,const std::string& verb)
{
  std::string monsterSize;
  if (Monster < player)
    monsterSize = "smaller";
  else if (Monster == player)
    monsterSize = "similarly sized";
  else if (Monster > player)
    monsterSize = "larger";
  
  std::cout << "You " << verb << " a " << monsterSize << " monster" << std::endl; 
  std::cout << Monster << std::endl;
}

void describeRoom(const Room& curRoom, const Entity& player)
{
  std::cout << curRoom;
  if (curRoom.hasMonster())
  {
    describeMonster(player, curRoom.getMonster(), "see");
  }
}

void lookAround(const Entity& player, const Dungeon& dungeon)
{
  describeRoom(dungeon.currentRoom(), player);
}

void scout(const Dungeon& dungeon,const Entity& player)
{
  if (dungeon.isLastRoom()) std::cout << "You see daylight ahead" << std::endl;
  else {
    std::cout << "You peek into the next room" << std::endl;
    describeRoom(dungeon.scout(),player);
  }
}

void rest(Dungeon& dungeon, Entity& player)
{
  if (dungeon.currentRoom().campfireBurnedOut())
  {
    std::cout << "The campfire has burned out" << std::endl;
  }
  else if (dungeon.currentRoom().hasCampfire() == false)
  {
    std::cout << "There is no campfire here" << std::endl;
  }
  else
  {
    int heal = dungeon.currentRoom().useCampfire();
    player += heal;
    std::cout << "You sit by the campfire and heal " << heal << " health" << std::endl;
  }
}

bool moveOn(Dungeon& dungeon)
{
  if (dungeon.currentRoom().hasMonster())
  {
    std::cout << "The monster blocks your way" << std::endl;
    return false;
  }
  else if (dungeon.isLastRoom() && dungeon.currentRoom().hasMonster() == false)
  {
    std::cout << "The room continues and opens up to the outside. You won against the dungeon" << std::endl;
    return true;
  }

  else
  {
    dungeon.advance();
    std::cout << "You enter room " << dungeon.getCurrent() << std::endl;
    return false;
  }
}

void train(const Dungeon& dungeon,Entity& player)
{
  if (dungeon.currentRoom().hasTrainingSpot() == false)
  {
    std::cout << "There is no training spot here" << std::endl;
    return;
  }

  std::cout << "How many damage points do you want to train? Each point costs " << dungeon.currentRoom().getTrainingCost() << " health" << std::endl;

  int n;
  std::cin >> n;
  if (n <= 0)
  {
    std::cout << "You decide not to train" << std::endl;
  }
  else if(n * dungeon.currentRoom().getTrainingCost() >= player.getCurrHealth())
  {
    std::cout << "You are too weak to train that much" << std::endl;
  }
  else
  {
    int points = n * dungeon.currentRoom().getTrainingCost();
    for (int i = 1; i <= n; i++)
    {
      player -= dungeon.currentRoom().getTrainingCost();
      ++player; // its ++ player and not player++ for not craeting a copy evry loop 
    }
    std::cout << "You train hard and gain " << n << " damage at the cost of " << points << " health" << std::endl;
  }
}

bool fight(Dungeon& dungeon, Entity& player)
{
  if(dungeon.currentRoom().hasMonster() == false)
  {
    std::cout << "There is no monster here" << std::endl;
    return true;
  }
  Entity& monster = dungeon.currentRoom().getMonster();
  describeMonster(player,monster,"encounter");

  while (true)
  {
    monster-= player;
    std::cout << "You deal " << player.getDamage() << " damage to the monster and leave it with " << monster.getCurrHealth() << " health" << std::endl;
    if (monster.isAlive() == false)
    {
      std::cout << "You defeat the monster and go on with your journey" << std::endl;
      dungeon.currentRoom().removeMonster();
      return true;
    }
    player -= monster;
    std::cout << "The monster deals " << monster.getDamage() << " damage to you and leaves you with " << player.getCurrHealth() << " health" << std::endl;
    if (player.isAlive() == false)
    {
      std::cout << "You lost to the dungeon" << std::endl;
      return false;
    }
  }
}

int main(int argc, char* argv[])
{
  Dungeon dungeon;
  dungeon.load(argv[3]); // load the file.txt
  Entity player("Player", std::stoi(argv[1]), std::stoi(argv[2])); // load the health and the demage of the player
  std::cout << "You enter room 0" << std::endl;
  bool playing = true;
  
  while (playing)
  {
    printMenu(player);
    int userChoice;
    std::cin >> userChoice;

    switch (userChoice)
    {
      case 1:
        lookAround(player,dungeon);
        break;

      case 2:
        rest(dungeon,player);
        break;
      
      case 3:
        train(dungeon,player);
        break;
        
      case 4:
        playing = fight(dungeon,player); // fight return true if the player is alive and false if not so we use it to manage the playing
        break;
        
      case 5:
        scout(dungeon,player);
        break;

      case 6:
        playing = !moveOn(dungeon); // moveOn return true if we finished the dungeon, !moveOn change it to false for end the playing
        break;
    }
  }

  return 0;
}