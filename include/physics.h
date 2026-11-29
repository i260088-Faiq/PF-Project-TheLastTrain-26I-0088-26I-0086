#ifndef PHYSICS_H
#define PHYSICS_H

#include "state.h"

// Movement validation, connectivity & resource adjustments
bool isDirectlyConnected(int fromfloor, int fromroom, int tofloor, int toroom,const char horizontalconn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],char& outconntype);

bool canTraverse(int targetfloor, int targetroom, char conntype,
                 const char inventory[MAX_INVENTORY_CAPACITY], int inventorycount,
                 int emergencytripsleft, bool lift2operational);

void applyResourceDelta(int& energy, int& time, int deltaenergy, int deltatime);
void applyScoreDelta(int& score, int deltascore);

bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventorycount, char itemsymbol);
bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventorycount, char itemsymbol);
bool removeItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventorycount, char itemsymbol);

#endif // PHYSICS_H
