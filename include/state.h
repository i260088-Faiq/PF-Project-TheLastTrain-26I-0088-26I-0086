#ifndef STATE_H
#define STATE_H

#include "config.h"

// Connection Type Constants (Stored in char or int 2D matrices)
const char CONN_NONE        = ' ';
const char CONN_DOOR        = 'D'; // Ordinary door
const char CONN_WINDOW      = 'W'; // Window traversal
const char CONN_LOCKED_DOOR = 'L'; // Locked door (requires Master Key)
const char CONN_SOLID_WALL  = '#'; // Wall partition (impassable)

const char CONN_STAIRS      = 'S'; // Staircase
const char CONN_LIFT1       = '1'; // Lift 1 (also marks the shaft in building.txt)
const char CONN_LIFT2       = '2'; // Lift 2

// Entity / Item Character Symbols (Stored in 2D/3D char arrays)
const char ENT_NONE             = ' ';
const char ENT_MASTER_KEY       = '<'; // Master Key
const char ENT_ENERGY_PACK      = ')'; // Energy Pack
const char ENT_EMERGENCY_TOOLKIT= '\\';// Emergency Toolkit
const char ENT_CLUE_4           = '4'; // Clue Digit 4
const char ENT_FUSE             = '*'; // Fuse
const char ENT_CAT              = '~'; // Stranded Cat
const char ENT_CONTROL_PANEL    = ';'; // Control Panel Terminal
const char ENT_LIFT_PASS        = '('; // Lift Pass
const char ENT_PASSENGER        = '!'; // Stranded Passenger
const char ENT_MEDICAL_KIT      = '%'; // Medical Kit
const char ENT_EMERGENCY_CARD   = '$'; // Emergency Access Card
const char ENT_CLUE_2           = '2'; // Clue Digit 2
const char ENT_CLUE_7           = '7'; // Clue Digit 7
const char ENT_CABINET_TRAIN_KEY= '^'; // Cabinet / Train Key
const char ENT_CAT_CARRIER      = '@'; // Cat Carrier
const char ENT_OBSERVATION_TOKEN= '&'; // Observation Token

// Index Constants for Parallel Objective Booleans
const int OBJ_MASTER_KEY        = 0;
const int OBJ_CLUE_4            = 1;
const int OBJ_CLUE_2            = 2;
const int OBJ_CLUE_7            = 3;
const int OBJ_CABINET_UNLOCKED  = 4;
const int OBJ_TRAIN_KEY         = 5;
const int OBJ_FUSE_COLLECTED    = 6;
const int OBJ_FUSE_INSTALLED    = 7;
const int OBJ_LIFT_PASS         = 8;
const int OBJ_LIFT2_ACTIVE      = 9;
const int OBJ_PASSENGER_RESCUED = 10;
const int OBJ_CAT_CARRIER       = 11;
const int OBJ_CAT_SECURED       = 12;
const int OBJ_TRAIN_PREPARED    = 13;
const int OBJ_MISSION_WON       = 14;
const int OBJ_MISSION_FAILED    = 15;
const int NUM_OBJECTIVES        = 16;

// Display names (index = floor-1, room-1 / objective index)
const char* const ROOM_NAMES[NUM_FLOORS][ROOMS_PER_FLOOR] = {
    { "Entrance Lobby",  "Reception",          "Waiting Area",         "Utility Room" },
    { "Lounge",          "Archive",            "Lab",                  "Meeting Room" },
    { "Stairwell Annex", "Security Vestibule", "Animal Room",          "Control Room" },
    { "First Aid Station","Medical Room",      "Maintenance Corridor", "Office" },
    { "Security Room",   "Train Boarding Platform", "Storage Room",    "Observation Deck" }
};
const char* const OBJECTIVE_NAMES[NUM_OBJECTIVES] = {
    "Master Key collected (+10)", "Clue Digit 4 found (+10)", "Clue Digit 2 found (+10)",
    "Clue Digit 7 found (+10)", "Cabinet unlocked with code 427 (+30)", "Train Key acquired (+10)",
    "Fuse collected", "Fuse installed at Control Panel (+20)", "Lift Pass collected (+20)",
    "Lift 2 operational (fuse + pass)", "Injured Passenger rescued (+100)", "Cat Carrier collected",
    "Cat secured (+100)", "Train prepared & boarded (+100)", "Full mission victory bonus (+100)",
    "Mission failed"
};

#endif // STATE_H
