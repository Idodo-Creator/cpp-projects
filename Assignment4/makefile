# makefile for the Dungeon project
# builds the program Dungeon from all the modules of the project

CXX = g++
CXXFLAGS = -std=c++11 -Wall -g
OBJS = Main.o Entity.o Room.o Dungeon.o

# linking all the object files into the program
# first rule = the default, so just "make" builds Dungeon
Dungeon: $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o Dungeon

# each object file depends on its .cpp and every header it uses, also through another header
# (Dungeon.h includes Room.h), so changing a header rebuilds everything that uses it
Main.o: Main.cpp Dungeon.h Room.h Entity.h
	$(CXX) $(CXXFLAGS) -c Main.cpp

Entity.o: Entity.cpp Entity.h
	$(CXX) $(CXXFLAGS) -c Entity.cpp

Room.o: Room.cpp Room.h Entity.h
	$(CXX) $(CXXFLAGS) -c Room.cpp

Dungeon.o: Dungeon.cpp Dungeon.h Room.h Entity.h
	$(CXX) $(CXXFLAGS) -c Dungeon.cpp

TARGET = Dungeon

# removes everything the build created
clean:
	rm -f $(OBJS) Dungeon