#include "../../include/level.h"
#include "../../include/util.h"
#include "../../include/physics.h"
#include <fstream>
#include <cstring>
#include <cctype>
#include<cstdlib>
#include <iostream>
using namespace std;

//Functions
const char* getEntityName( char entitySymbol){
switch(entitySymbol)
{
case  ENT_MASTER_KEY:
return "Master Key";
case ENT_ENERGY_PACK :
return "Energy Pack";
case ENT_EMERGENCY_TOOLKIT :
return "Emergency Toolkit";
case  ENT_CLUE_4:
return "Clue Digit 4";
case  ENT_FUSE:
return "Fuse";
case  ENT_CAT:
return "Cat";
case ENT_CONTROL_PANEL :
return "Control Panel";
case ENT_LIFT_PASS :
return "Lift Pass";
case  ENT_PASSENGER:
return "Injured Passenger";
case  ENT_MEDICAL_KIT:
return "Medical Kit";
case  ENT_EMERGENCY_CARD:
return "Emergency Access Card";
case ENT_CLUE_2 :
return "Clue Digit 2";
case  ENT_CLUE_7:
return "Clue Digit 7";
case  ENT_CABINET_TRAIN_KEY:
return "Cabinet / Train Key";
case ENT_CAT_CARRIER :
return "Cat Carrier";
case  ENT_OBSERVATION_TOKEN :
return "Observation Token";
default :
return "Unknown Item";
}
} //we hanvenot used break because we used return
bool loadInitialState(const char* filename,int&playerfloor,int&playerroom,int& energy, int&time,int&score ,char inventory[MAX_INVENTORY_CAPACITY] ,int& inventoryCount,bool objectives[NUM_OBJECTIVES],int&emergencytripsleft) 
{
ifstream in(filename);
if(! in.is_open()) 
return false;
playerfloor = 0;
playerroom=0;
energy= INITIAL_ENERGY;
time=INITIAL_TIME;
score=INITIAL_SCORE;
inventoryCount=0;
emergencytripsleft=0;
for(int i=0;i< NUM_OBJECTIVES;i++) 
objectives[i]=false;
(void)inventory;
char line[MAX_LINE_LEN]; //it define max limit len of a line to aoid overflow
while(in.getline(line, MAX_LINE_LEN)) {
trimWhitespace(line);
char* colon = strchr(line, ':');
if(colon==NULL)
continue;
*colon = '\0';
char* key=line;
char* value=colon+1;
trimWhitespace(key);
trimWhitespace(value);
bool yes =stringEquals(value, "YES");
if( stringEquals(key, "INITIAL_ENERGY"))
energy = atoi(value);
else if( stringEquals(key,"INITIAL_TIME"))
 time = atoi(value);
else if( stringEquals(key,"INITIAL_SCORE"))
score = atoi(value);
else if( stringEquals(key,"PASSENGER_RESCUED"))
 objectives[OBJ_PASSENGER_RESCUED] = yes;
else if( stringEquals(key,"CAT_RESCUED"))
objectives[OBJ_CAT_SECURED] = yes;
else if( stringEquals(key,"CABINET_UNLOCKED"))
 objectives[OBJ_CABINET_UNLOCKED] = yes;
else if( stringEquals(key,"TRAIN_KEY_COLLECTED"))
objectives[OBJ_TRAIN_KEY] = yes;
else if( stringEquals(key,"FUSE_INSTALLED"))
objectives[OBJ_FUSE_INSTALLED] = yes;
else if( stringEquals(key,"LIFT_PASS_COLLECTED"))
objectives[OBJ_LIFT_PASS] = yes;
else if( stringEquals(key,"TRAIN_PREPARED"))
objectives[OBJ_TRAIN_PREPARED] = yes;
 else {
 }
}
objectives[OBJ_LIFT2_ACTIVE] = objectives[OBJ_FUSE_INSTALLED] && objectives[OBJ_LIFT_PASS];
return true;
}
bool validateStartingRoom( int startingfloor,int startingroom, const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR -1 ])
{
 if(startingfloor <1 || startingfloor > NUM_FLOORS ||  startingroom <1 || startingroom > ROOMS_PER_FLOOR ) 
 return false;
 bool visited[NUM_FLOORS][ROOMS_PER_FLOOR];
 for(int i=0;i<NUM_FLOORS;i++){
 for(int j=0;j<ROOMS_PER_FLOOR;j++)
 visited[i][j]=false;
 }
 int queuefloors[TOTAL_ROOMS] ,queuerooms[TOTAL_ROOMS];
 int head=0, tail=0 ;
 queuefloors[tail]=startingfloor;
 queuerooms[tail]=startingroom;
 tail++;
 visited[startingfloor-1][startingroom-1]=true;
 while(head<tail)
 {
  int f=queuefloors[head],r=queuerooms[head];
  head++;
  for(int nf = 1;nf<=NUM_FLOORS;nf++)
  {
   for(int nr=1;nr<=ROOMS_PER_FLOOR;nr++) 
   {
     char conn;
     if(visited[nf-1][nr-1]) 
     continue;
     if(!isDirectlyConnected(f,r,nf,nr,horizontalConn,conn)) 
     continue;
     visited[nf-1][nr-1]=true;
     queuefloors[tail]=nf;
     queuerooms[tail]=nr;
     tail++;
    }
  }
 }
return visited[4][1];
}bool loadBuildingMap(const char* filename,char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) 
{
ifstream in(filename);
if (!in.is_open()) 
{
cout<<"error:cannot open"<<filename <<endl;
return false;
}
//this code clean already present data
for(int floor=0;floor<(NUM_FLOORS);floor++)
{
 for(int room=0;room<(ROOMS_PER_FLOOR - 1);room++)
 horizontalConn[floor][room]=CONN_NONE;
 for(int room=0;room<(ROOMS_PER_FLOOR);room++)
 {
  entityCounts[floor][room]=0;
  for(int entity=0;entity<MAX_ENTITIES_PER_ROOM;entity++) 
  roomEntities[floor][room][entity]=ENT_NONE;
 }
}
const char* symbols="<)\\4*~;(!%$27^@&" ;
bool floorSeen[NUM_FLOORS];
for(int i=0;i<NUM_FLOORS;i++)
 floorSeen[i]=false;
char line[MAX_LINE_LEN];
char itemLine[MAX_LINE_LEN];
while(in.getline(line, MAX_LINE_LEN))
{
  int cols[4]; //remember location noo of floor and room
  int found = 0; //count how many labels found
  int len = (int)strlen(line); //for storing length of a line
  for (int i = 0; i + 4 < len && found < 4; i++) 
  {
   if (line[i] == 'F' && isdigit((unsigned char)line[i + 1]) && line[i + 2] == '-'   && line[i + 3] == 'R' && isdigit((unsigned char)line[i + 4])) 
    {
     cols[found] = i;
     found++;
     i +=4;
    }
  }
  if(found!=4) 
  continue;
   int floorIdx=line[cols[0] + 1] - '1';
   if (floorIdx<0||floorIdx>= NUM_FLOORS||floorSeen[floorIdx])
    {
      cout<<"Error: bad floor number in the map"<<endl;
      return false;
     }
   for(int i=0;i<(ROOMS_PER_FLOOR-1);i++) 
   {
    char token[8];
    int n=0;
    for(int c=(cols[i]+5);c<cols[i + 1] && n<7;c++)
     {
      if(line[c]!=' ')
        token[n++]=line[c];
     }
        token[n] = '\0';
      if(stringEquals(token,"D"))
       horizontalConn[floorIdx][i]=CONN_DOOR;
      else if(stringEquals(token,"W"))
       horizontalConn[floorIdx][i]=CONN_WINDOW;
      else if(stringEquals(token,"L")) 
       horizontalConn[floorIdx][i]=CONN_LOCKED_DOOR;
      else if(stringEquals(token,"#"))
       horizontalConn[floorIdx][i]=CONN_SOLID_WALL;
      else if(stringEquals(token,"L1"))
       horizontalConn[floorIdx][i]=CONN_LIFT1;
       else 
       {
        cout<<"Error: unknown connector'"<<token<<"' on floor"<<(floorIdx + 1)<<endl;
        return false;
       }
    }
    if (!in.getline(itemLine, MAX_LINE_LEN))
     {
      cout<<"Error: the map ends before the items of floor"<<(floorIdx+1)<<endl;
      return false;
     }
     int itemLen=(int)strlen(itemLine);
     for(int r=0;r<ROOMS_PER_FLOOR;r++) 
     {
      int start=(cols[r]-2);
      int end=(r<ROOMS_PER_FLOOR-1)?(cols[r + 1] - 2):cols[3] - 2 + (cols[3] - cols[2]);
      if(start<0)start=0;
      for(int c=start;c<end && c<itemLen ;c++)
       {
        if(itemLine[c]=='\0'||strchr(symbols,itemLine[c])==NULL) 
          continue;
        int copies=(itemLine[c]==ENT_ENERGY_PACK)? 2:1; 
        for(int k=0;k<copies;k++) 
        {
         if(entityCounts[floorIdx][r]>=MAX_ENTITIES_PER_ROOM) 
         {
          cout<<"Error: too many items in one room"<<endl;
          return false;
         }
        roomEntities[floorIdx][r][entityCounts[floorIdx][r]] = itemLine[c];
        entityCounts[floorIdx][r]++;
       }
      }
     }
     floorSeen[floorIdx] = true;
}
for(int f=0;f<NUM_FLOORS;f++)
 {
  if(!floorSeen[f])
   {
    cout<<"Error: floor"<<(f + 1)<<" is missing from the map"<<endl;
    return false;
   }
 }
return true;
}

























