#include <iostream>
#include "level.h"
using namespace std;
int main(){
    char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1];
    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];
    int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR];

    cout << loadBuildingMap("data/building.txt", horizontalConn, roomEntities, entityCounts) << endl;
}