#include "../../include/viewer_iface.h"
#include "../../include/level.h"
#include <iostream>
using namespace std;

void renderDashboard(int playerFloor, int playerRoom, int energy, int time, int score, const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, int emergencyTripsLeft) 
{
cout<<"\n----------------------------------------------\n";
cout<<"Location : F"<< playerFloor << "-R"<< playerRoom <<" ("<< ROOM_NAMES[playerFloor - 1][playerRoom - 1] <<")\n";
cout<<"Energy   : "<< energy <<"/"<< RESOURCE_CAP << "    Time: "<< time << "/" << RESOURCE_CAP <<"\n";
cout<<"Score    : "<< score <<"    Emergency lift trips: " <<emergencyTripsLeft <<"\n";
cout<<"Inventory ("<< inventoryCount <<"/" << MAX_INVENTORY_CAPACITY <<"):";
if (inventoryCount==0) 
cout<< " empty";
for (int i=0; i<inventoryCount; i++) 
cout<<" "<< inventory[i] <<"=" << getEntityName(inventory[i]) <<";";
cout<<"\n----------------------------------------------\n";
}

void renderRoomDetails(int floor, int room, const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCount) 
{
cout<< "\n--- F"<< floor <<"-R" << room <<": " << ROOM_NAMES[floor - 1][room - 1] <<" ---\n";
int shown=0;
for (int i=0; i<entityCount; i++) 
{
char sym=roomEntities[floor - 1][room - 1][i];
if (sym==ENT_CLUE_4 || sym==ENT_CLUE_2 || sym==ENT_CLUE_7) continue;   // clues stay hidden until 'inspect'
cout<<"  "<<sym<<"  "<<getEntityName(sym)<<"\n";
 shown++;
}
 if (shown==0) 
 cout <<"  (nothing visible - try 'inspect')\n";
}

void renderAsciiBuilding(int playerFloor, int playerRoom)
{
// connectors 
const char* conn[NUM_FLOORS][3] = {{ "--D--", "--D--", "--W--" }, { "--W--", "--#--", "--D--" }, { "--L--", "--W--", "--D--" }, { "--D--", "=L1==", "--D--" },{ "--W--", "=L1==", "--D--" }};
cout<<"\n  *Fx-Ry* = you are here\n\n";
for (int f=NUM_FLOORS; f >= 1; f--) {
cout<<"  ";
for (int r=1; r<=ROOMS_PER_FLOOR; r++) {
 bool here=(f==playerFloor && r==playerRoom);
cout<< (here ? '*' : '[') << "F" << f << "-R" << r << (here ? '*' : ']');
if (r<ROOMS_PER_FLOOR) 
cout<< conn[NUM_FLOORS - f][r - 1];
}
if (f==5 || f==4 || f==2)
cout<<"  <=L2";
cout<<"\n";
}
cout<<"\n  D=door W=window L=locked door #=wall  L1=Lift 1 (F1<->F2, R2/R3)\n";
cout<<"  Stairs join R1 of F1-F2, F2-F3 and F4-F5.  Lift 2 stops at R4 of F2, F4, F5.\n";
}

void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES])
{
cout<<"\nOBJECTIVES\n";
for (int i=0; i< NUM_OBJECTIVES - 1; i++) {
cout<<"  "<<(objectives[i] ? "[x] " : "[ ] ")<<OBJECTIVE_NAMES[i]<<"\n";
 }
}
