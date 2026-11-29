#include "../../include/logger.h"
#include "../../include/util.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <filesystem>
#include <cstring>

bool saveGameStateToFile(const char* filename, int playerFloor, int playerRoom, int energy, int time, int score, const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft, const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],  const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
std::error_code ec;
std::filesystem::create_directories(std::filesystem::path(filename).parent_path(), ec);
std::ofstream out(filename);
if (!out.is_open()) 
return false;

out<<"LAST_TRAIN_SAVE_V1\n";
out<<"PLAYER_FLOOR: "<<playerFloor<<"\n";
out<<"PLAYER_ROOM: "<<playerRoom<<"\n";
out<<"ENERGY: "<<energy<<"\n";
out<<"TIME: "<<time<<"\n";
out<<"SCORE: "<<score<<"\n";
out<<"EMERGENCY_TRIPS_LEFT: "<<emergencyTripsLeft<<"\n";
out<<"INVENTORY_COUNT: "<<inventoryCount<<"\n";
out<<"INVENTORY:";
for (int i=0; i<inventoryCount; i++)
 out<<' '<<inventory[i];
out<<"\nOBJECTIVES: ";
for (int i=0; i<NUM_OBJECTIVES; i++) 
out<<(objectives[i] ? '1' : '0');
out<<"\nROOMS:\n";
for (int f=0; f<NUM_FLOORS; f++) 
{
for (int r=0; r<ROOMS_PER_FLOOR; r++) {
out<<"F"<<f + 1 <<"-R"<<r + 1<<": "<< entityCounts[f][r];
for (int e=0; e<entityCounts[f][r]; e++) out<<' '<<roomEntities[f][r][e];
out<<"\n";
 }
}
out<<"END\n";
out.flush();
return out.good();
}

bool loadGameStateFromFile(const char* filename, int& playerFloor, int& playerRoom, int& energy, int& time, int& score, char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft, char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) 
{
 std::ifstream in(filename);
 if (!in.is_open()) 
 return false;

char word[MAX_NAME_LEN];
int tFloor, tRoom, tEnergy, tTime, tScore, tTrips, tInvCount;
char tInv[MAX_INVENTORY_CAPACITY];
char tObjText[NUM_OBJECTIVES + 1];
char tEnt[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];
int tCount[NUM_FLOORS][ROOMS_PER_FLOOR];

in>>std::setw(MAX_NAME_LEN) >> word;
 if (!stringEquals(word, "LAST_TRAIN_SAVE_V1")) 
 return false;

in>>std::setw(MAX_NAME_LEN)>>word>>tFloor;
in>>std::setw(MAX_NAME_LEN)>>word>>tRoom;
in>>std::setw(MAX_NAME_LEN)>>word>>tEnergy;
in>>std::setw(MAX_NAME_LEN)>>word>>tTime;
in>>std::setw(MAX_NAME_LEN)>>word>>tScore;
in>>std::setw(MAX_NAME_LEN)>>word>>tTrips;
in>>std::setw(MAX_NAME_LEN)>>word>>tInvCount;
if (!in || tFloor < 1 || tFloor > NUM_FLOORS || tRoom < 1 || tRoom > ROOMS_PER_FLOOR) 
return false;
if (tEnergy < 0 || tEnergy > RESOURCE_CAP || tTime < 0 || tTime > RESOURCE_CAP || tScore < 0) 
return false;
if (tTrips < 0 || tTrips > EMERGENCY_TRIPS) 
return false;
if (tInvCount < 0 || tInvCount > MAX_INVENTORY_CAPACITY) 
return false;

in>>std::setw(MAX_NAME_LEN) >> word;                       
for (int i=0; i < tInvCount; i++) 
in>>tInv[i];
in>>std::setw(MAX_NAME_LEN) >> word >> std::setw(NUM_OBJECTIVES + 1) >> tObjText;   // OBJECTIVES: 0101...
if (!in || strlen(tObjText) != (size_t)NUM_OBJECTIVES) 
return false;

in>>std::setw(MAX_NAME_LEN)>>word;                       
for (int f=0; f<NUM_FLOORS; f++) {
 for (int r=0; r<ROOMS_PER_FLOOR; r++) {
  in>> std::setw(MAX_NAME_LEN)>>word>>tCount[f][r];   
if (!in || tCount[f][r] < 0 || tCount[f][r] > MAX_ENTITIES_PER_ROOM) 
return false;
for (int e=0; e<MAX_ENTITIES_PER_ROOM; e++)
 tEnt[f][r][e] = ENT_NONE;
for (int e=0; e<tCount[f][r]; e++)
in>>tEnt[f][r][e];
 }
}
in >> std::setw(MAX_NAME_LEN) >> word;
if (!in || !stringEquals(word, "END")) 
return false;
    
playerFloor = tFloor;
playerRoom = tRoom;
energy = tEnergy;
time = tTime;
score = tScore;
emergencyTripsLeft = tTrips;
inventoryCount = tInvCount;
for (int i = 0; i < tInvCount; i++)
 inventory[i] = tInv[i];
for (int i = 0; i < NUM_OBJECTIVES; i++)
 objectives[i] = (tObjText[i] == '1');
for (int f = 0; f < NUM_FLOORS; f++) {
 for (int r = 0; r < ROOMS_PER_FLOOR; r++) {
 entityCounts[f][r] = tCount[f][r];
 for (int e = 0; e < MAX_ENTITIES_PER_ROOM; e++)
  roomEntities[f][r][e] = tEnt[f][r][e];
 }
}
return true;
}

void writeGameSummaryReport(const char* filename, int score, int remainingEnergy, int remainingTime, const bool objectives[NUM_OBJECTIVES], bool victory) 
{
std::error_code ec;
std::filesystem::create_directories(std::filesystem::path(filename).parent_path(), ec);
std::ofstream out(filename);
if (!out.is_open()) 
{
std::cerr << "Error: could not write " << filename << "\n";
return;
}

out << "THE LAST TRAIN - FINAL REPORT\n";
out << "Result           : " << (victory ? "VICTORY" : "DEFEAT / NOT COMPLETED") << "\n";
out << "Final Score      : " << score << "\n";
out << "Remaining Energy : " << remainingEnergy << "\n";
out << "Remaining Time   : " << remainingTime << "\n\n";
out << "OBJECTIVES\n";
for (int i = 0; i < NUM_OBJECTIVES - 1; i++) {
out << (objectives[i] ? "[x] " : "[ ] ") << OBJECTIVE_NAMES[i] << "\n";
 }
}
