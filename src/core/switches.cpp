#include "../../include/switches.h"
#include "../../include/physics.h"
#include "../../include/util.h"

// Lift 1 
bool canUseLift1(int fromFloor, int toFloor) 
{
return (fromFloor==1 && toFloor==2) || (fromFloor==2 && toFloor==1);
}
// Lift 2 
bool canUseLift2(int fromFloor, int toFloor, bool lift2Operational, int emergencyTripsLeft) 
{
bool fromOk = (fromFloor==2 || fromFloor==4 || fromFloor==5);
bool toOk = (toFloor==2 || toFloor==4 || toFloor==5);
 if (!fromOk || !toOk || fromFloor==toFloor) 
 return false;
return lift2Operational || emergencyTripsLeft > 0;
}
// Door opens while having Master Key 
bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount) 
{
return hasItem(inventory, inventoryCount, ENT_MASTER_KEY);
}
//  fuse, chck the player is in F3-R4.
bool installFuseControlPanel(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES], int& score) 
{
if (objectives[OBJ_FUSE_INSTALLED])
 return false;
if (!removeItem(inventory, inventoryCount, ENT_FUSE)) 
return false;
objectives[OBJ_FUSE_INSTALLED] = true;
applyScoreDelta(score, SCORE_INSTALL_FUSE);
if (objectives[OBJ_LIFT_PASS]) 
objectives[OBJ_LIFT2_ACTIVE] = true;   // fuse + pass = Lift 2 works
return true;
}
// Valid = clues + code is 427
bool verifyCabinetCode(const char* enteredCode, const bool objectives[NUM_OBJECTIVES])
{
if (!(objectives[OBJ_CLUE_4] && objectives[OBJ_CLUE_2] && objectives[OBJ_CLUE_7]))
return false;
return stringEquals(enteredCode, "427");
}
