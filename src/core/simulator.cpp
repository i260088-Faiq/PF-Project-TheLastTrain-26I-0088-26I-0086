#include "../../include/simulator.h"
#include "../../include/physics.h"
#include "../../include/switches.h"
#include "../../include/logger.h"
#include "../../include/viewer_iface.h"
#include "../../include/level.h"
#include "../../include/util.h"
#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;
//functions
bool handleMoveCommand(int targetFloor, int targetRoom,int& currentFloor, int& currentRoom,int& energy, int& time,const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,int& emergencyTripsLeft, bool lift2Operational)
{
 char conn = CONN_NONE;
 if(!isDirectlyConnected(currentFloor,currentRoom, targetFloor,targetRoom, horizontalConn, conn))
 {
  if(conn==CONN_SOLID_WALL)  
   cout<<"[X] A solid wall - there is no passage"<<endl;
  else if (conn == CONN_LIFT1) 
   cout<<"[X] Only the Lift 1 shaft is there - ride it to the other floor."<<endl;
  else 
   cout<<"[X] That room is not directly connected to yours."<<endl;
  return false;
 }
 bool allowed=canTraverse(targetFloor,targetRoom,conn,inventory,inventoryCount,emergencyTripsLeft,lift2Operational);
 if(conn==CONN_LIFT1) 
 allowed=allowed && canUseLift1(currentFloor,targetFloor);
 if(conn==CONN_LIFT2) 
 allowed=allowed && canUseLift2(currentFloor,targetFloor,lift2Operational,emergencyTripsLeft);
 if(!allowed)
 {
  if(conn==CONN_LOCKED_DOOR) 
  cout<<"[X] The door is locked. You need the Master Key."<<endl;
  else 
  cout<<"[X] Lift 2 is out of service. Install the Fuse AND hold the Lift Pass, or use the Emergency Access Card."<<endl;
  return false;
 }
  int dE=COST_MOVE_ORDINARY_ENERGY,dT=COST_MOVE_ORDINARY_TIME;
  if(conn==CONN_WINDOW) 
  {
  dE=COST_MOVE_WINDOW_ENERGY;
  dT=COST_MOVE_WINDOW_TIME; 
  }
  if(conn==CONN_LIFT1||conn==CONN_LIFT2) 
  { 
   dE=COST_MOVE_LIFT_ENERGY; 
   dT=COST_MOVE_LIFT_TIME; 
  }
  if(conn==CONN_LIFT2 && !lift2Operational) 
  emergencyTripsLeft--;
  applyResourceDelta(energy,time,dE,dT);
  currentFloor=targetFloor;
  currentRoom=targetRoom;
  cout<<"[OK] You move to F"<<targetFloor<<"-R"<<targetRoom<<"("<<ROOM_NAMES[targetFloor-1][targetRoom-1]<<").[Energy"<<dE<<",Time"<<dT<<"]"<<endl;
  return true;
}
bool handleInspectCommand(int currentFloor,int currentRoom,int& energy, int& time,const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCount,bool objectives[NUM_OBJECTIVES],int& score)
{
 applyResourceDelta(energy,time,COST_INSPECT_ENERGY,COST_INSPECT_TIME);
 cout<<"[OK]You search the room.[Energy"<<COST_INSPECT_ENERGY<<",Time"<<COST_INSPECT_TIME<<"]"<<endl;
 bool found=false;
 for (int i=0;i<entityCount;i++)
  {
   char sym=roomEntities[currentFloor-1][currentRoom-1][i];
   int flag=-1;
   if(sym==ENT_CLUE_4)
    flag=OBJ_CLUE_4;
   if(sym==ENT_CLUE_2)
    flag=OBJ_CLUE_2;
   if(sym==ENT_CLUE_7)
    flag=OBJ_CLUE_7;
   if(flag>=0 && !objectives[flag])
    {
     objectives[flag]=true;
     applyScoreDelta(score,SCORE_CLUE_FOUND);
     cout<<"  Hidden clue found: "<<getEntityName(sym)<<"  (+"<<SCORE_CLUE_FOUND<<"score)"<<endl;
     found=true;
    }
  }
  if(!found) 
  cout<<"      Nothing new turns up."<<endl;
  return true;
}
bool handleCollectCommand(char itemSymbol,int currentFloor,int currentRoom,int& energy,int& time,int& score,char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int& entityCount,char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,bool objectives[NUM_OBJECTIVES])
{
if(itemSymbol==ENT_NONE) 
{
cout<<"[X] Unknown item.Try e.g.'collect key'"<<endl;
return false;
}
int index=-1;
for(int i=0;i<entityCount;i++)
{
if(roomEntities[currentFloor-1][currentRoom-1][i]==itemSymbol)
{
 index=i;
 break;
}
}
if(index<0) 
{
cout<<"[X] no "<<getEntityName(itemSymbol)<<" in this room"<<endl;
return false;
}
if(itemSymbol==ENT_CLUE_4 ||itemSymbol==ENT_CLUE_2 || itemSymbol==ENT_CLUE_7)
{
cout<<"[X] Clue digits are found with 'inspect'."<<endl;
return false;
}
if(itemSymbol==ENT_CAT||itemSymbol==ENT_PASSENGER||itemSymbol==ENT_CONTROL_PANEL)
{
cout<<"[X]cannot pick that up."<<endl;
return false;
}
if(itemSymbol==ENT_CABINET_TRAIN_KEY && !objectives[OBJ_CABINET_UNLOCKED])
{
 cout<<"[X]cabinet is locked. Use 'unlock <code>'."<<endl;
 return false;
}
bool usedAtOnce=(itemSymbol==ENT_ENERGY_PACK || itemSymbol==ENT_EMERGENCY_TOOLKIT ||itemSymbol == ENT_OBSERVATION_TOKEN);
if(!usedAtOnce && inventoryCount>=MAX_INVENTORY_CAPACITY)
{
 cout<<"[X]Inventory is full."<<endl;
 return false;
}
int dE=COST_ITEM_PICKUP_ENERGY, dT=COST_ITEM_PICKUP_TIME;
if(itemSymbol==ENT_ENERGY_PACK) 
dE +=BONUS_ENERGY_PACK;
if(itemSymbol==ENT_EMERGENCY_TOOLKIT)
 dE +=BONUS_EMERGENCY_TOOLKIT;
if(itemSymbol==ENT_OBSERVATION_TOKEN)
 dT +=BONUS_OBSERVATION_TOKEN;
applyResourceDelta(energy,time,dE,dT);
if(!usedAtOnce) 
addItem(inventory, inventoryCount, itemSymbol);
for(int i=index;i<entityCount-1;i++)
{
 roomEntities[currentFloor-1][currentRoom-1][i]=roomEntities[currentFloor-1][currentRoom-1][i+1];
}
roomEntities[currentFloor-1][currentRoom-1][entityCount-1]=ENT_NONE;
entityCount--;
cout<<"[OK]Collected"<<getEntityName(itemSymbol)<<"[Energy"<<((dE>0)?"+":"")<<dE<<"Time"<<(dT>0?"+":"")<<dT<<"]"<<endl;
if(itemSymbol==ENT_MASTER_KEY)
 {
 objectives[OBJ_MASTER_KEY]=true;
 applyScoreDelta(score,SCORE_KEY_COLLECT);
 } 
 else if(itemSymbol==ENT_FUSE)
 {
  objectives[OBJ_FUSE_COLLECTED]=true;
 }
 else if(itemSymbol==ENT_LIFT_PASS)
 {
  objectives[OBJ_LIFT_PASS]=true;
  applyScoreDelta(score,SCORE_LIFT_PASS);
  if(objectives[OBJ_FUSE_INSTALLED]) 
  {
  objectives[OBJ_LIFT2_ACTIVE]=true;
  cout<<"   Lift 2 is now OPERATIONAL!"<<endl;
  }
 } 
 else if(itemSymbol==ENT_CAT_CARRIER)
 {
 objectives[OBJ_CAT_CARRIER]=true;
 } 
 else if(itemSymbol==ENT_CABINET_TRAIN_KEY)
 {
  objectives[OBJ_TRAIN_KEY]=true;
  applyScoreDelta(score,SCORE_TRAIN_KEY);
 }
 return true;
}
bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,int& energy, int& time, int& score,char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,bool objectives[NUM_OBJECTIVES])
{
 if(!hasItem(inventory,inventoryCount,itemSymbol))
 {
  cout<<"[X] not carrying that."<<endl;
  return false;
 }
 if(itemSymbol==ENT_FUSE)
 {
 if(currentFloor!=3 || currentRoom!=4)
  {
  cout << "  [X] The Fuse goes into the Control Panel in F3-R4."<<endl;
  return false;
  }
  if(!installFuseControlPanel(inventory,inventoryCount,objectives,score))
  return false;
  cout<<"[OK] Fuse installed.(+"<<SCORE_INSTALL_FUSE<<"score)"<<endl;
  if(objectives[OBJ_LIFT2_ACTIVE]) 
  cout<<"     Lift 2 is now OPERATIONAL!"<<endl;
  } 
  else if(itemSymbol==ENT_MEDICAL_KIT)
  {
  if(currentFloor!=4 || currentRoom!=1)
  {
   cout<<"[X] Injured Passenger is in F4-R1."<<endl;
   return false;
  }
  removeItem(inventory,inventoryCount,ENT_MEDICAL_KIT);
  objectives[OBJ_PASSENGER_RESCUED]=true;
  applyScoreDelta(score,SCORE_RESCUE_PASSENGER);
  cout<<"[OK] Injured Passenger is treated and ready to travel!(+"<<SCORE_RESCUE_PASSENGER<<" score)"<<endl;
  }
  else if(itemSymbol==ENT_CAT_CARRIER)
  {
   if(currentFloor!=3 || currentRoom!=3)
    {
     cout<<"[X] The Cat is in F3-R3."<<endl;
     return false;
    }
   removeItem(inventory, inventoryCount, ENT_CAT_CARRIER);
   objectives[OBJ_CAT_SECURED] = true;
   applyScoreDelta(score, SCORE_SECURE_CAT);
   cout << "  [OK] The Cat is in the carrier - secured! (+" << SCORE_SECURE_CAT << " score)"<<endl;
   }
   else if(itemSymbol==ENT_CABINET_TRAIN_KEY)
   {
    if(currentFloor!=5 || currentRoom!=2)
   {
    cout<<"[X]The Train Key is used at the Train Boarding Platform (F5-R2)."<<endl;
    return false;
   }
   if(!objectives[OBJ_PASSENGER_RESCUED] || !objectives[OBJ_CAT_SECURED])
   {
    cout<<"[X] The train cannot leave: the Passenger and the Cat must both be safe first."<<endl;
    return false;
   }
   objectives[OBJ_TRAIN_PREPARED]=true;
   objectives[OBJ_MISSION_WON]=true;
   applyScoreDelta(score,SCORE_PREPARE_TRAIN);
   applyScoreDelta(score,SCORE_MISSION_VICTORY);
   cout<<"[OK]The train is prepared and everyone is aboard! (+"<<SCORE_PREPARE_TRAIN+SCORE_MISSION_VICTORY<<"score)"<<endl;
   }
   else 
   {
    cout << "  [X] That item has no use here (keys, passes and cards work automatically).\n";
    return false;
   }
   applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
   cout << "       [Energy " << COST_ITEM_USE_ENERGY << ", Time " << COST_ITEM_USE_TIME << "]\n";
   return true;
}
bool handleUnlockCabinetCommand(const char* code,int currentFloor,int currentRoom,bool objectives[NUM_OBJECTIVES], int& score,char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int& entityCount) 
{
if(currentFloor!=5 || currentRoom!=1)
{
cout<<"[X] The cabinet is in F5-R1."<<endl;
return false;
}
bool cabinetHere=false;
for (int i=0;i<entityCount;i++)
{
if(roomEntities[currentFloor-1][currentRoom-1][i]==ENT_CABINET_TRAIN_KEY)
cabinetHere=true;
}
if (!cabinetHere || objectives[OBJ_CABINET_UNLOCKED])
{
cout<<"[X] The cabinet is already open."<<endl;
return false;
}
if(!(objectives[OBJ_CLUE_4] && objectives[OBJ_CLUE_2] && objectives[OBJ_CLUE_7]))
{
cout<<"[X] You have not found all three clue digits yet."<<endl;
return false;
}
if(!verifyCabinetCode(code,objectives))
{
cout<<"[X] Wrong code."<<endl;
return false;
}
objectives[OBJ_CABINET_UNLOCKED]=true;
applyScoreDelta(score,SCORE_CABINET_UNLOCK);
cout<<"[OK] Click! The cabinet opens.(+"<<SCORE_CABINET_UNLOCK<<"score)Now 'collect trainkey'."<<endl;
return true;
}
bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES])
{
 return (objectives[OBJ_MISSION_WON] || energy<=0 || time<=0);
}
void runSimulation(int& playerFloor,int& playerRoom,int& energy,int& time,int& score,char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
const char* itemNames[]={ "key", "masterkey", "pack", "energypack", "toolkit", "fuse", "pass", "liftpass","kit", "medkit", "medicalkit", "card", "emergencycard", "trainkey", "cabinet","carrier", "catcarrier", "token", "observationtoken" };
const char itemSymbols[] ={ ENT_MASTER_KEY, ENT_MASTER_KEY, ENT_ENERGY_PACK, ENT_ENERGY_PACK, ENT_EMERGENCY_TOOLKIT,ENT_FUSE, ENT_LIFT_PASS, ENT_LIFT_PASS, ENT_MEDICAL_KIT, ENT_MEDICAL_KIT,ENT_MEDICAL_KIT, ENT_EMERGENCY_CARD, ENT_EMERGENCY_CARD, ENT_CABINET_TRAIN_KEY,ENT_CABINET_TRAIN_KEY, ENT_CAT_CARRIER, ENT_CAT_CARRIER, ENT_OBSERVATION_TOKEN,ENT_OBSERVATION_TOKEN };
const int NUM_NAMES=19;
const char* symbolList="<)\\4*~;(!%$27^@&";
renderAsciiBuilding(0, 0);   // no player yet, so no room is highlighted
cout<<endl;
cout <<"MISSION: rescue the Injured Passenger and the Cat, crack the cabinet code for the Train Key,"<<endl<<"then prepare the train at the Boarding Platform (F5-R2) before Energy or Time runs out."<<endl<<"Type a starting room (e.g. F4-R2) to begin. 'help' lists the commands."<<endl;
bool started = false;
bool quit = false;
bool paused = false;
bool inputEnded = false;
char line[MAX_LINE_LEN];
while(!checkEndConditions(energy,time,objectives) && !quit && !paused)
{
cout<<endl<<(started?">":"start>")<< flush;
if(!cin.getline(line, MAX_LINE_LEN))
{
 if(cin.eof())
 {
  inputEnded=true;
  break;
 }
 cin.clear();    
 cin.ignore(1000000, '\n');
 continue;
}
trimWhitespace(line);
if(line[0]=='\0')
continue;
int digits[3]={ 0, 0, 0 };
int digitCount=0;
for(int i=0;line[i]!='\0';i++)
{
 if(isdigit((unsigned char)line[i]))
 {
  if(digitCount<3)
   digits[digitCount]=line[i]-'0';
  digitCount++;
 }
}
char* cmd = line;
char* arg = line + strlen(line);
char* space = strchr(line, ' ');
if(space!=NULL)
{
 *space='\0';
 arg=space+1;
 trimWhitespace(arg);
}
for(int i=0;cmd[i]!='\0';i++)
cmd[i]=(char)tolower((unsigned char)cmd[i]);
char name[MAX_NAME_LEN];
int n=0;
for(int i=0;arg[i]!='\0' && n<MAX_NAME_LEN-1;i++)
{
 if(arg[i]!=' ')name[n++]=(char)tolower((unsigned char)arg[i]);
}
name[n]='\0';
char symbol=ENT_NONE;
if(n==1 && strchr(symbolList,name[0])!=NULL)
symbol=name[0];
for(int i=0;i<NUM_NAMES;i++)
{
if(stringEquals(name,itemNames[i]))
symbol=itemSymbols[i];
}
const int f = playerFloor;
const int r = playerRoom;
if(stringEquals(cmd, "quit") || stringEquals(cmd, "q")) 
{
quit = true;
continue;
}
if(stringEquals(cmd,"load"))
{
 if(loadGameStateFromFile(SAVE_FILE, playerFloor, playerRoom, energy, time, score, inventory,inventoryCount, objectives, emergencyTripsLeft, roomEntities, entityCounts))
 {
  started = true;
  cout<<"[OK] Game loaded."<<endl;
 }
 else 
 {
  cout<<"[X] No valid save file - nothing changed."<<endl;
 }
}
else if(!started)
{
 if(digitCount==2 && validateStartingRoom(digits[0],digits[1],horizontalConn)) 
 {
  playerFloor=digits[0];
  playerRoom=digits[1];
  started=true;
  cout<<"[OK] Starting in F"<<playerFloor<<"-R"<<playerRoom<<"."<<endl;
 } 
 else 
 {
  cout<<"[X] Type a room like F4-R2 (floor 1-5, room 1-4), or 'load'."<<endl;
 }
}
else if(stringEquals(cmd, "move") || stringEquals(cmd, "go") || stringEquals(cmd, "m"))
{
 if(digitCount!=2)
  cout<<"[X]Which room?e.g.'move F4-R1'or'move 4 1'"<<endl;
 else 
  handleMoveCommand(digits[0],digits[1],playerFloor,playerRoom,energy,time,horizontalConn,inventory, inventoryCount, emergencyTripsLeft, objectives[OBJ_LIFT2_ACTIVE]);
}
else if(stringEquals(cmd, "inspect") || stringEquals(cmd, "i"))
{
 handleInspectCommand(f,r,energy,time,roomEntities,entityCounts[f-1][r-1],objectives,score);
} 
else if(stringEquals(cmd, "collect") || stringEquals(cmd, "take"))
{
 if(handleCollectCommand(symbol,f,r,energy,time,score,roomEntities,entityCounts[f-1][r-1],inventory, inventoryCount, objectives))
 {
  if(symbol==ENT_EMERGENCY_CARD)
   emergencyTripsLeft=EMERGENCY_TRIPS;
 }
} 
else if(stringEquals(cmd, "use") || stringEquals(cmd, "u"))
{
 handleUseCommand(symbol,f,r,energy,time,score,inventory,inventoryCount,objectives);
} 
else if(stringEquals(cmd, "unlock"))
{
 if(handleUnlockCabinetCommand(name,f,r,objectives,score,roomEntities,entityCounts[f-1][r-1]))
 {
  applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
  cout<<"  [Energy "<<COST_ITEM_USE_ENERGY<<", Time "<<COST_ITEM_USE_TIME<<"]"<<endl;
 }
}
else if(stringEquals(cmd, "look") || stringEquals(cmd, "l") || stringEquals(cmd, "status") || stringEquals(cmd, "inventory") || stringEquals(cmd, "s") || stringEquals(cmd, "map"))
{
 // nothing to print here: the map, dashboard and room details are shown after every command
}
else if(stringEquals(cmd, "objectives") || stringEquals(cmd, "obj"))
{
 renderObjectivesChecklist(objectives);
}
else if(stringEquals(cmd, "clear"))
{
 clearScreen();
} 
else if(stringEquals(cmd,"help") || stringEquals(cmd, "h"))
{
 cout<<endl;
 cout<<"COMMANDS"<<endl<<"move <room>  e.g. 'move F4-R1' or 'move 4 1'"<<endl<<"  inspect         search the room for hidden clue digits"<<endl<<"  collect <item>  e.g. 'collect key', 'collect fuse'"<<endl<<"  use <item>      e.g. 'use fuse', 'use kit', 'use carrier', 'use trainkey'"<<endl<<"  unlock <code>   enter the cabinet code in F5-R1"<<endl<<"  look | status | map | objectives | help"<<endl<<"  save | load     write / restore the save file"<<endl<<"  pause           save and leave        quit   abandon the mission"<<endl<<"Rejected commands cost no Energy or Time."<<endl;
} 
else if(stringEquals(cmd, "save") || stringEquals(cmd, "pause"))
{
 if(saveGameStateToFile(SAVE_FILE,f,r,energy,time,score,inventory,inventoryCount,objectives,emergencyTripsLeft,roomEntities,entityCounts))
 {
  cout<<"[OK] Game saved to "<< SAVE_FILE << "."<<endl;
  if(stringEquals(cmd, "pause"))
   paused=true;
 }
 else 
 {
  cout<<"[X] Could not write the save file."<<endl;
 }
} 
else 
{
 cout<<"[X] Unknown command '"<<cmd<<"'. Type 'help'."<<endl;
}

// Every turn ends with the same screen, in this order:
// (the command feedback was printed above) -> map -> dashboard -> room details.
// Nothing is drawn once the game is over, or before a starting room is chosen.
if(started && !paused && !checkEndConditions(energy,time,objectives))
{
 renderAsciiBuilding(playerFloor,playerRoom);
 renderDashboard(playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,emergencyTripsLeft);
 renderRoomDetails(playerFloor,playerRoom,roomEntities,entityCounts[playerFloor-1][playerRoom-1]);
}
} //296
if (paused) return;
bool victory=objectives[OBJ_MISSION_WON];
if(!victory &&(energy<=0 || time<=0)) 
 objectives[OBJ_MISSION_FAILED]=true;
if(victory)
 printHeader("MISSION COMPLETE - VICTORY!");
else if(energy <= 0)
 printHeader("MISSION FAILED - OUT OF ENERGY");
else if(time<=0) 
printHeader("MISSION FAILED - TIME EXPIRED");
else if(inputEnded) 
printHeader("INPUT ENDED");
else 
printHeader("MISSION ABANDONED");
cout<<"Final score:"<<score<<"  Energy:"<<energy<<"  Time:"<<time<<endl;
renderObjectivesChecklist(objectives);
writeGameSummaryReport(SUMMARY_FILE,score,energy,time,objectives,victory);
cout<<endl<<"Summary written to"<<SUMMARY_FILE <<""<<endl;
}
