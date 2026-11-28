#include "level.h"
#include "util.h"
#include <fstream>
#include <string>
#include <iostream>
using namespace std;
// Modular implementation using primitive arrays for map parsing and verification

bool loadBuildingMap(const char* filename,
                     char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                     char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                     int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){

                        for (int i = 0; i < NUM_FLOORS; i++){
                            for (int j = 0; j < ROOMS_PER_FLOOR; j++){
                                if (j != ROOMS_PER_FLOOR - 1) horizontalConn[i][j] = CONN_NONE;
                                entityCounts[i][j] = 0;
                                for (int k = 0; k < MAX_ENTITIES_PER_ROOM; k++) roomEntities[i][j][k] = ENT_NONE;
                            }
                        }
                        
                        ifstream file(filename);
                        if (!file) return false;
                        string line;
                        int count = 0;
                        while (getline(file,line)){
                            int length = line.length();
                            if (length <= 11) continue;
                            if (line[10] != 'F' || line[11] < '1' || line[11] > '5') continue;
                            else count++;
                            int floor = (line[11] - '0') - 1;
                            cout << "found floor " << floor+1 << " index " << floor << endl;
                            if (count == 5) break;
                        }
                        file.close();
                        if (count == 5) return true;
                        else return false;
                    }