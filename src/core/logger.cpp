#include "logger.h"
#include "util.h"
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

// File persistence for savegame.txt and game_summary.txt using primitive variables

bool saveGameStateToFile(const char* filename,int playerFloor, int playerRoom,int energy, 
    int time, int score,const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
    const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
    const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
    const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    ofstream file(filename);

    if (!file) {cout << "Error opening file for writing: "; return false;}

    file << "PLAYER_FLOOR: "<< playerFloor << endl;
    file << "PLAYER_ROOM: "<< playerRoom << endl;
    file << "ENERGY: "<< energy << endl;
    file << "TIME: "<< time << endl;
    file << "SCORE: "<< score << endl;

    file << "INVENTORY_COUNT: "<< inventoryCount << endl;

    file << "INVENTORY_ITEMS: "<< endl;
    for (int i=0 ; i<inventoryCount ; i++ ) file << (int)inventory[i] << endl;

    file << "OBJECTIVES" << endl;
    for (int i=0 ; i<NUM_OBJECTIVES; i++) file << objectives[i] << endl;
    
    file << "EMERGENCY_TRIPS_LEFT: " << emergencyTripsLeft << endl;

    for (int f=0; f<NUM_FLOORS; f++) {
        for (int r=0 ; r<ROOMS_PER_FLOOR; r++) {
            file << entityCounts[f][r] << endl;

            for (int e=0; e<entityCounts[f][r]; e++) {
                file << (int)roomEntities[f][r][e] << endl;
            }
        }
    }

    file.close();
    return true;
}


bool loadGameStateFromFile(const char* filename,int& playerFloor, int& playerRoom,
    int& energy, int& time, int& score,char inventory[MAX_INVENTORY_CAPACITY], 
    int& inventoryCount,bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
    int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    int f, r, e, t, s, invcount, trips;
    char invtemp[MAX_INVENTORY_CAPACITY]={};
    bool objtemp[NUM_OBJECTIVES]={};
    int entcounttemp[NUM_FLOORS][ROOMS_PER_FLOOR] = {};
    char entemp[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM]={};

    ifstream file(filename);

    if (!file) {cout << "Error loading file for reading" << endl; return false;}

    string label;
    file >> label >> f;
    file >> label >> r;
    file >> label >> e;
    file >> label >> t;
    file >> label >> s;
    file >> label >> invcount;

    if (!file) return false;

    if (f>NUM_FLOORS || r>ROOMS_PER_FLOOR || f<1 || r<1 || invcount>MAX_INVENTORY_CAPACITY || invcount<0) return false;
    if (e<0 || e>MAX_ENERGY, t<0 || t>MAX_TIME, s<0, trips<0 || trips>3) return false;

    file>>label;
    for (int i=0 ; i<invcount ; i++) 
    {
        int code;
        file >> code;
        invtemp[i] = (char)code;
    }

    file>>label;
    for (int i=0 ; i<NUM_OBJECTIVES ; i++) 
    {
        int code;
        file >> code;
        objtemp[i] = (code != 0);
    }

    file >> label >> trips;

    for (int f=0 ; f<NUM_FLOORS ; f++)
    for (int r=0 ; r<ROOMS_PER_FLOOR ; r++) {
        int count;
        file >> count;
        if(count<0 || count>MAX_ENTITIES_PER_ROOM) return false;
        entcounttemp[f][r] = count;
        for (int e=0 ; e<count; e++) {
            int code;
            file >> code;
            entemp[f][r][e] = (char)code;
        }
    }

    if (!file) return false;

    playerFloor=f;
    playerRoom=r;
    energy=e;
    time=t;
    score=s;
    inventoryCount=invcount;
    for (int i=0 ; i<invcount; i++) inventory[i]=invtemp[i];
    for (int i=0 ; i<NUM_OBJECTIVES ; i++) objectives[i]=objtemp[i];
    emergencyTripsLeft=trips;
    for (int fl = 0; fl < NUM_FLOORS; fl++) {
    for (int rm = 0; rm < ROOMS_PER_FLOOR; rm++) {
        entityCounts[fl][rm] = entcounttemp[fl][rm];
        for (int en = 0; en < entcounttemp[fl][rm]; en++) {
            roomEntities[fl][rm][en] = entemp[fl][rm][en];}
        }
    }
    return true;
}