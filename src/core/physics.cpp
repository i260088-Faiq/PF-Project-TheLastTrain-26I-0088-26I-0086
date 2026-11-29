#include "../../include/physics.h"
#include "../../include/switches.h"
#include <cstdlib>
#include "../../include/util.h"
#include<iostream>
// functions
bool isDirectlyConnected(int fromfloor, int fromroom, int tofloor, int toroom,const char horizontalconn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],char& outconntype)
{
 outconntype = CONN_NONE;
if(fromfloor<1||fromfloor>NUM_FLOORS||tofloor<1||tofloor>NUM_FLOORS)
 return false;
if(fromroom<1||fromroom>ROOMS_PER_FLOOR||toroom<1||toroom>ROOMS_PER_FLOOR)
 return false;
if(fromfloor==tofloor && fromroom==toroom) 
return false;
if(fromfloor==tofloor)
 {
  if(abs(fromroom-toroom)!=1)
   return false;
   int left=(fromroom<toroom)? fromroom : toroom;
        outconntype=horizontalconn[fromfloor-1][left-1];
        return outconntype ==CONN_DOOR||outconntype==CONN_WINDOW||outconntype== CONN_LOCKED_DOOR;
 }
 int low = (fromfloor < tofloor) ? fromfloor : tofloor;
 int high = (fromfloor < tofloor) ? tofloor : fromfloor;
    // Staircases (always R1) F1-F2, F2-F3, F4-F5
 if(fromroom==1 && toroom==1 &&((low==1 && high==2)||(low==2 && high==3)||(low==4 && high==5))) 
 {
  outconntype = CONN_STAIRS;
  return true;
 }
    // Lift #1 floors 1 and 2, rooms R2 and R3
 if(low==1 && high==2 && (fromroom==2||fromroom==3)&&(toroom==2||toroom==3))
  {
   outconntype=CONN_LIFT1;
   return true;
  }
// Lift 2: only R4 of floors 2, 4 and 5
  if(fromroom==4 && toroom==4 && (fromfloor==2|| fromfloor==4 || fromfloor==5)&& (tofloor==2|| tofloor==4|| tofloor==5))
   {
    outconntype = CONN_LIFT2;
    return true;
   }
  return false;
}
bool canTraverse(int targetfloor, int targetroom, char conntype,const char inventory[MAX_INVENTORY_CAPACITY], int inventorycount,int emergencytripsleft, bool lift2operational) 
{
 (void)targetfloor;
 (void)targetroom;
 if(conntype==CONN_DOOR|| conntype==CONN_WINDOW|| conntype==CONN_STAIRS|| conntype== CONN_LIFT1 )
  return true;
 if(conntype==CONN_LOCKED_DOOR)
  return unlockFloor3Door(inventory,inventorycount);
 if(conntype==CONN_LIFT2)
  return (lift2operational|| (hasItem(inventory,inventorycount,ENT_EMERGENCY_CARD) &&emergencytripsleft>0));
  return false;   // wall or nothing
}
void applyResourceDelta(int&energy,int&time,int deltaenergy,int deltatime)
{
 energy = clampInt(energy + deltaenergy, 0, RESOURCE_CAP);
 time = clampInt(time + deltatime, 0, RESOURCE_CAP);
}
void applyScoreDelta(int& score, int deltascore)
 {
  score += deltascore;
  if(score < 0)
   score = 0;
}
bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventorycount, char itemsymbol) 
{
 for(int i=0;i<inventorycount;i++)
  {
   if(inventory[i]==itemsymbol)
   return true;
  }
  return false;
}
bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventorycount, char itemSymbol) 
{
 if(inventorycount>=MAX_INVENTORY_CAPACITY) 
  return false;
  inventory[inventorycount]=itemSymbol;
  inventorycount++;
  return true;
}
bool removeItem(char inventory[MAX_INVENTORY_CAPACITY],int& inventorycount, char itemsymbol) 
{
 for(int i=0;i<inventorycount;i++)
  {
   if(inventory[i]==itemsymbol) 
   {
    for(int j=i;j<inventorycount-1;j++)
     inventory[j]=inventory[j + 1];
     inventorycount--;
     return true;
   }
  }
 return false;
}


































