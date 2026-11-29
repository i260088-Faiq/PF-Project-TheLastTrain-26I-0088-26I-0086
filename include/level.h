#ifndef LEVEL_H
#define LEVEL_H

#include "state.h"

// Building & Level Parsing using primitive parallel arrays
bool loadBuildingMap( const char* filename,char horizontalconn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],char roomentities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entitycounts[NUM_FLOORS][ROOMS_PER_FLOOR] );

bool loadInitialState( const char* filename,int& playerfloor, int& playerroom,int& energy, int& time, int& score,char inventory[MAX_INVENTORY_CAPACITY], int& inventorycount,bool objectives[NUM_OBJECTIVES], int& emergencytripsleft);

bool validateStartingRoom( int startingfloor, int startingroom,const char horizontalconn[NUM_FLOORS][ROOMS_PER_FLOOR - 1] );

const char* getEntityName(char entitySymbol); 

#endif // LEVEL_H
