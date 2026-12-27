#ifndef DUNGEON_H_
#define DUNGEON_H_
#include <string>
#include "Room.h"

class Dungeon
{
private:
    Room* m_rooms;
    int m_size;
    int m_current;

public:
    // The dungeon starts empty and points to the first room.
    Dungeon() : m_rooms(nullptr), m_size(0), m_current(0) {};
    ~Dungeon();

    void load(const std::string& path);

    Room& operator[](int index);
    const Room& operator[](int index) const;

    Room& currentRoom();
    int getCurrent() const;
    const Room& currentRoom() const;

    bool isLastRoom() const;
    void advance();
    const Room& scout() const;
};

#endif