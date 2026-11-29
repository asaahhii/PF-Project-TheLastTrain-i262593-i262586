#include "physics.h"
#include "util.h"

// Movement validation and resource adjustments without structures
static int absolute(int val){
    if (val < 0) val = -val;
    return val;
}
bool isDirectlyConnected(int fromF, int fromR, int toF, int toR,
                         const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                         char& outConnType){
                            outConnType = CONN_NONE;
                            if (fromF < 1 || fromF > NUM_FLOORS ||
                                toF < 1 || toF > NUM_FLOORS ||
                                fromR < 1 || fromR > ROOMS_PER_FLOOR ||
                                toR < 1 || toR > ROOMS_PER_FLOOR ||
                                (fromF == toF && fromR == toR)) return false;
                            
                            if (fromF == toF){
                                if (absolute(fromR - toR) == 1){
                                    int c;
                                    if (fromR < toR) c = fromR - 1;
                                    else c = toR - 1;
                                    if (horizontalConn[fromF-1][c] == CONN_DOOR){
                                        outConnType = CONN_DOOR;
                                        return true;
                                    }
                                    else if (horizontalConn[fromF-1][c] == CONN_WINDOW){
                                        outConnType = CONN_WINDOW;
                                        return true;
                                    }
                                    else if (horizontalConn[fromF-1][c] == CONN_LOCKED_DOOR){
                                        outConnType = CONN_LOCKED_DOOR;
                                        return true;
                                    }
                                    else return false;
                                }
                            }

                            if (fromR == toR && fromR == 1){
                                if ((fromF == 1 && toF == 2) || (fromF == 2 && toF == 3) || (fromF == 4 && toF == 5) ||
                                    (fromF == 2 && toF == 1) || (fromF == 3 && toF == 2) || (fromF == 5 && toF == 4)){
                                    outConnType = CONN_DOOR;
                                    return true;
                                }
                            }

                            if (((fromR == 2 || fromR == 3) && (toR == 2 || toR == 3)) && ((fromF == 1 && toF == 2) || (fromF == 2 && toF == 1))){
                                outConnType = CONN_LIFT1;
                                return true;
                            }

                            if ((fromR == toR && fromR == 4) && (fromF != toF && (fromF == 2 || fromF == 4 || fromF == 5) && (toF == 2 || toF == 4 || toF ==5))){
                                outConnType = CONN_LIFT2;
                                return true;
                            }

                            return false;
                         }

bool canTraverse(int targetFloor, int targetRoom, char connType,
                 const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                 int emergencyTripsLeft, bool lift2Operational){
                    (void)targetFloor;
                    (void)targetRoom;
                    switch (connType){
                        case CONN_DOOR: return true;
                        case CONN_WINDOW: return true;
                        case CONN_LOCKED_DOOR:
                            if (hasItem(inventory, inventoryCount, ENT_MASTER_KEY)) return true;
                            break;
                        case CONN_LIFT1: return true;
                        case CONN_LIFT2:
                            if (lift2Operational || emergencyTripsLeft > 0) return true;
                            break;
                    }
                    return false;
                 }

void applyResourceDelta(int& energy, int& time, int deltaEnergy, int deltaTime){
    energy += deltaEnergy;
    time += deltaTime;
    energy = clampInt(energy, 0, MAX_ENERGY);
    time = clampInt(time, 0, MAX_TIME);
}
void applyScoreDelta(int& score, int deltaScore){
    score += deltaScore;
}

bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, char itemSymbol){
    for (int i = 0; i < inventoryCount; i++){
        if (inventory[i] == itemSymbol) return true;
    }
    return false;
}

bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol){
    if (inventoryCount == MAX_INVENTORY_CAPACITY) return false;
    inventory[inventoryCount] = itemSymbol;
    inventoryCount++;
    return true;
}

bool removeItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol){
    int i,j;
    for (i = 0; i < inventoryCount; i++){
        if (inventory[i] == itemSymbol){
            for (j = i; j < inventoryCount-1; j++){
                inventory[j] = inventory[j+1];
            }
            inventory[j] = ENT_NONE;
            inventoryCount--;
            return true;
        }
    }
    return false;
}