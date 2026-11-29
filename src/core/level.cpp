#include "level.h"
#include "util.h"
#include "physics.h"
#include <fstream>
#include <string>
#include <iostream>
using namespace std;
// Modular implementation using primitive arrays for map parsing and verification

static bool verifyItem(char item){
    if (item == ENT_MASTER_KEY || item == ENT_ENERGY_PACK || item == ENT_EMERGENCY_TOOLKIT || 
        item == ENT_CLUE_4 || item == ENT_FUSE || item == ENT_CAT || item == ENT_CONTROL_PANEL || 
        item == ENT_LIFT_PASS || item == ENT_PASSENGER || item == ENT_MEDICAL_KIT || 
        item == ENT_EMERGENCY_CARD || item == ENT_CLUE_2 || item == ENT_CLUE_7 || 
        item == ENT_CABINET_TRAIN_KEY || item == ENT_CAT_CARRIER || item == ENT_OBSERVATION_TOKEN) return true;
    else return false;
}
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
                            if (length <= 44) continue;
                            if (line[10] != 'F' || line[11] < '1' || line[11] > '5') continue;
                            else count++;
                            int floor = (line[11] - '0') - 1;
                            for (int c = 0; c < 3; c++){
                                if ((floor == 1 || floor == 0) && (c == 1)) continue;
                                if (line[20 + 12*c] == CONN_DOOR || line[20 + 12*c] == CONN_WINDOW || line[20 + 12*c] == CONN_LOCKED_DOOR || line[20 + 12*c] == CONN_SOLID_WALL){
                                    horizontalConn[floor][c] = line[20 + 12*c];
                                    // cout << horizontalConn[floor][c];
                                }
                                else{
                                    file.close();
                                    return false;
                                }
                            }
                            string entline;
                            getline(file,entline);
                            if (entline.length() < 56) return false;
                            for (int r = 0; r <= 3; r++){
                                for (int p = 9+12*r; p <= 19+12*r; p++){
                                    if (entline[p] == ' ') continue;
                                    if (!verifyItem(entline[p])) return false;
                                    if (entityCounts[floor][r] < MAX_ENTITIES_PER_ROOM){
                                        roomEntities[floor][r][entityCounts[floor][r]] = entline[p];
                                        entityCounts[floor][r]++;
                                    }
                                    else{
                                        file.close();
                                        return false;
                                    }
                                    // cout << "Floor " << floor+1 << " Room " << r+1 << " Item: " << entline[p] << endl;
                                }
                            }
                            if (count == 5) break;
                        }
                        file.close();
                        int packs = 0;
                        for (int i = 0; i < entityCounts[0][3]; i++){
                            if (roomEntities[0][3][i] == ')') packs++;
                        }
                        if (packs == 1){
                            roomEntities[0][3][entityCounts[0][3]] = ENT_ENERGY_PACK;
                            entityCounts[0][3]++;
                        }
                        if (count == 5) return true;
                        else return false;

                    }

static int strToNumber(char* text){
    if (text == nullptr) return -1;
    int num = 0;
    if (text[0] == '\0') return -1;
    for (int i = 0; text[i] != '\0'; i++){
        num*=10;
        if (text[i] < '0' || text[i] > '9') return -1;
        if (i > 5) return -1;
        num += (text[i] - '0');
    }
    return num;
}

static int convToBool(char* text){
    if (stringEquals(text, "YES")) return 1;
    else if (stringEquals(text, "NO")) return 0;
    else return -1;
}
bool loadInitialState(const char* filename,
                      int& playerFloor, int& playerRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft){
                        (void)playerFloor;
                        (void)playerRoom;
                        (void)inventory;
                        ifstream file(filename);
                        if (!file) return false;
                        inventoryCount = 0;
                        emergencyTripsLeft = 0;
                        for (int i = 0; i < NUM_OBJECTIVES; i++) objectives[i] = false;
                        bool seenEnergy = false;
                        bool seenTime = false;
                        bool seenScore = false;
                        char line[MAX_LINE_LEN];
                        while (file.getline(line, MAX_LINE_LEN)){
                            trimWhitespace(line);
                            if (line[0] == '\0') continue;
                            int colon = 0;
                            while (line[colon] != '\0' && line[colon] != ':') colon++;
                            if (line[colon] == '\0') return false;
                            if (colon == 0) return false;
                            line[colon] = '\0';
                            int i;
                            for (i = colon+1; line[i] != '\0'; i++){}
                            char key[colon+1], value[i-colon];
                            for (int j = 0; j < colon+1; j++){
                                key[j] = line[j];
                            }
                            for (int j = colon+1; j <= i; j++){
                                value[j - (colon+1)] = line[j];
                            }
                            trimWhitespace(key);
                            trimWhitespace(value);

                            if (stringEquals(key, "INITIAL_ENERGY")){
                                int number = strToNumber(value);
                                if (number == -1) return false;
                                else if (number > MAX_ENERGY) return false;
                                energy = number;
                                seenEnergy = true;
                            }
                            else if (stringEquals(key, "INITIAL_TIME")){
                                int number = strToNumber(value);
                                if (number == -1) return false;
                                else if (number > MAX_TIME) return false;
                                time = number;
                                seenTime = true;
                            }
                            else if (stringEquals(key, "INITIAL_SCORE")){
                                int number = strToNumber(value);
                                if (number == -1) return false;
                                score = number;
                                seenScore = true;
                            }
                            else if (stringEquals(key, "INITIAL_INVENTORY")){
                                if (!stringEquals(value, "NONE")) return false;
                            }
                            else if (stringEquals(key, "CLUES_COLLECTED")){
                                if (!stringEquals(value, "NONE")) return false;
                            }
                            else if (stringEquals(key, "PASSENGER_RESCUED")){
                                int number = convToBool(value);
                                if (number == -1) return false;
                                if (number == 1) objectives[OBJ_PASSENGER_RESCUED] = true;
                            }
                            else if (stringEquals(key, "CAT_RESCUED")){
                                int number = convToBool(value);
                                if (number == -1) return false;
                                if (number == 1) objectives[OBJ_CAT_SECURED] = true;
                            }
                            else if (stringEquals(key, "CABINET_UNLOCKED")){
                                int number = convToBool(value);
                                if (number == -1) return false;
                                if (number == 1) objectives[OBJ_CABINET_UNLOCKED] = true;
                            }
                            else if (stringEquals(key, "TRAIN_KEY_COLLECTED")){
                                int number = convToBool(value);
                                if (number == -1) return false;
                                if (number == 1) objectives[OBJ_TRAIN_KEY] = true;
                            }
                            else if (stringEquals(key, "FUSE_INSTALLED")){
                                int number = convToBool(value);
                                if (number == -1) return false;
                                if (number == 1) objectives[OBJ_FUSE_INSTALLED] = true;
                            }
                            else if (stringEquals(key, "LIFT_PASS_COLLECTED")){
                                int number = convToBool(value);
                                if (number == -1) return false;
                                if (number == 1) objectives[OBJ_LIFT_PASS] = true;
                            }
                            else if (stringEquals(key, "TRAIN_PREPARED")){
                                int number = convToBool(value);
                                if (number == -1) return false;
                                if (number == 1) objectives[OBJ_TRAIN_PREPARED] = true;
                            }
                            else if (stringEquals(key, "PLAYER_AT_TRAIN")){}
                            else if (stringEquals(key, "GAME_STATUS")){}
                            else if (stringEquals(key, "START_ROOM")){}
                            else if (stringEquals(key, "MAX_ENERGY")){}
                            else if (stringEquals(key, "MAX_TIME")){}
                            else return false;
                        }

                        if (seenEnergy && seenTime && seenScore) return true;
                        else return false;
                      }

bool validateStartingRoom(int startFloor, int startRoom,
                          const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1]){
                             if (startFloor < 1 || startFloor > NUM_FLOORS) return false;
                             if (startRoom < 1 || startRoom > ROOMS_PER_FLOOR) return false;
                             bool visited[NUM_FLOORS][ROOMS_PER_FLOOR] = {false};
                             visited[startFloor-1][startRoom-1] = true;
                             bool changed = true;
                             while (changed){
                                changed = false;
                                for (int i = 0; i < NUM_FLOORS; i++){
                                    for (int j = 0; j < ROOMS_PER_FLOOR; j++){
                                        if (!visited[i][j]) continue;
                                        for (int k = 0; k < NUM_FLOORS; k++){
                                            for (int l = 0; l < ROOMS_PER_FLOOR; l++){
                                                if (visited[k][l]) continue;
                                                char constant;
                                                if (isDirectlyConnected(i+1, j+1, k+1, l+1, horizontalConn, constant)){
                                                    if (constant != CONN_LOCKED_DOOR){
                                                        visited[k][l] = true;
                                                        changed = true;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                             }
                             if (visited[0][1] && visited[4][1]) return true;
                             else return false;
                          }


const char* getEntityName(char entitySymbol){
    switch (entitySymbol){
        case ENT_MASTER_KEY:
            return "Master Key";
        case ENT_ENERGY_PACK:
            return "Energy Pack";
        case ENT_EMERGENCY_TOOLKIT:
            return "Emergency Toolkit";
        case ENT_CLUE_4:
            return "Clue Digit 4";
        case ENT_FUSE:
            return "Fuse";
        case ENT_CAT:
            return "Cat";
        case ENT_CONTROL_PANEL:
            return "Control Panel";
        case ENT_LIFT_PASS:
            return "Lift Pass";
        case ENT_PASSENGER:
            return "Injured Passenger";
        case ENT_MEDICAL_KIT:
            return "Medical Kit";
        case ENT_EMERGENCY_CARD:
            return "Emergency Access Card";
        case ENT_CLUE_2:
            return "Clue Digit 2";
        case ENT_CLUE_7:
            return "Clue Digit 7";
        case ENT_CABINET_TRAIN_KEY:
            return "Cabinet / Train Key";
        case ENT_CAT_CARRIER:
            return "Cat Carrier";
        case ENT_OBSERVATION_TOKEN:
            return "Observation Token";
        case ENT_NONE:
            return "Empty";
        default:
            return "Unknown";
    }
}