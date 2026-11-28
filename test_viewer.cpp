#include "viewer_iface.h"
#include <iostream>

// Temporary stubs: delete when Person A pushes the real versions
const char* getEntityName(char) { return "?"; }
void printHeader(const char*) {}

int main()
{
    // ---------- 1. renderAsciiBuilding ----------
    std::cout << "\n##### TEST: renderAsciiBuilding #####\n";
    renderAsciiBuilding(1, 1);
    renderAsciiBuilding(2, 3);
    renderAsciiBuilding(5, 4);
    renderAsciiBuilding(0, 0);   // invalid: expect NO [P], no crash

    // ---------- 2. renderObjectivesChecklist ----------
    std::cout << "\n##### TEST: renderObjectivesChecklist #####\n";
    bool objectives[NUM_OBJECTIVES] = { false };
    std::cout << "--- all false ---\n";
    renderObjectivesChecklist(objectives);

    objectives[OBJ_MASTER_KEY] = true;
    objectives[OBJ_CLUE_7] = true;
    objectives[OBJ_CAT_SECURED] = true;
    objectives[OBJ_MISSION_FAILED] = true;   // last one: checks the full 16
    std::cout << "--- Master Key, Clue 7, Cat Secured, Mission Failed true ---\n";
    renderObjectivesChecklist(objectives);

    // ---------- 3. renderDashboard ----------
    std::cout << "\n##### TEST: renderDashboard #####\n";
    char inventory[MAX_INVENTORY_CAPACITY] = { '<', ')' };

    std::cout << "--- 2 items ---\n";
    renderDashboard(2, 3, 87, 40, 30, inventory, 2, 0);

    std::cout << "--- empty inventory ---\n";
    renderDashboard(1, 1, 100, 50, 0, inventory, 0, 0);

    std::cout << "--- full inventory, 3 emergency trips ---\n";
    char full[MAX_INVENTORY_CAPACITY] = { '<', ')', ')', '\\', '*', '(', '$', '@', '%', '^' };
    renderDashboard(5, 2, 12, 3, 520, full, MAX_INVENTORY_CAPACITY, 3);

    // ---------- 4. renderRoomDetails ----------
    std::cout << "\n##### TEST: renderRoomDetails #####\n";
    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM] = {};
    int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR] = {};

    // F3-R2 holds Clue 4 and the Fuse (array index [2][1])
    roomEntities[2][1][0] = '4';
    roomEntities[2][1][1] = '*';
    entityCounts[2][1] = 2;

    std::cout << "--- F3-R2 (2 entities) ---\n";
    renderRoomDetails(3, 2, roomEntities, entityCounts[2][1]);

    std::cout << "--- F1-R1 (empty) ---\n";
    renderRoomDetails(1, 1, roomEntities, entityCounts[0][0]);

    std::cout << "--- F9-R9 (invalid: expect error message, no crash) ---\n";
    renderRoomDetails(9, 9, roomEntities, 0);

    return 0;
}