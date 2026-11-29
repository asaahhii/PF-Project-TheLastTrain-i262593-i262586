#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"

#include "level.h"
#include <iostream>
#include <sstream>
#include <string>
#include <fstream>
using namespace std;

// Modular simulation loop using primitive variables

// ---- Session log: a dynamic array of C-strings that doubles when full ----
static void appendLog(char**& log, int& count, int& cap, const string& entry) {
    if (count == cap) {
        int newCap = (cap == 0) ? 8 : cap * 2;
        char** bigger = new char*[newCap];
        for (int i = 0; i < count; i++) bigger[i] = log[i];
        delete[] log;
        log = bigger;
        cap = newCap;
    }
    int len = entry.length();
    log[count] = new char[len + 1];
    for (int i = 0; i < len; i++) log[count][i] = entry[i];
    log[count][len] = '\0';
    count++;
}

static void addLogEntry(char**& log, int& count, int& cap, const string& command,
                        int floor, int room, int energy, int time, int score) {
    ostringstream out;
    out << (count + 1) << ". " << command << " -> F" << floor << "-R" << room
        << "  E:" << energy << " T:" << time << " S:" << score;
    appendLog(log, count, cap, out.str());
}

static void writeSessionLog(const char* filename, char** log, int count) {
    ofstream file(filename, ios::app);
    if (!file) return;
    file << "\nSESSION LOG (" << count << " entries):" << endl;
    for (int i = 0; i < count; i++) file << log[i] << endl;
}

static void freeLog(char**& log, int& count, int& cap) {
    for (int i = 0; i < count; i++) delete[] log[i];
    delete[] log;
    log = nullptr;
    count = 0;
    cap = 0;
}

void runSimulation(int& playerFloor, int& playerRoom,
    int& energy, int& time, int& score,
    char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
    bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
    char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
    int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
    {
        int f,r; 
        string start;
        bool status;
        char** sessionLog = nullptr;
        int logCount = 0;
        int logCap = 0;
        string pending = "";

        while (true){ 
        cout << "Enter your starting Floor and Room (2 3): ";
        if (!getline(cin, start)) return;
        istringstream in(start);
        in >> f >> r; 
        if (!in) { cout << "Please type two numbers." << endl; continue; }

        status=validateStartingRoom(f,r,horizontalConn);
        if (!status) {cout << "Invalid Starting Room" << endl; continue;}
        playerFloor=f;
        playerRoom=r;
        addLogEntry(sessionLog, logCount, logCap, "START", playerFloor, playerRoom, energy, time, score);
        break;
        }

        while (true) {
            if (pending != "") {
                addLogEntry(sessionLog, logCount, logCap, pending, playerFloor, playerRoom, energy, time, score);
                pending = "";
            }
            renderAsciiBuilding(playerFloor, playerRoom);
            renderDashboard(playerFloor, playerRoom, energy, time, score, inventory, inventoryCount,emergencyTripsLeft);
            string line;
            string command;
            bool ok=false;
            char symbol=' ';
            cout << "Enter a command: ";
            if (!getline(cin,line)) break;
            pending = line;

            istringstream in(line);
            in >> command;
            if (!in) {cout << "Try Again. (Type help for menu)" << endl; continue;}

            if (command == "move") {
            int tf, tr;
            in >> tf >> tr;
            if (!in) { cout << "Usage: move <floor> <room>" << endl; continue; }
            handleMoveCommand(tf, tr, playerFloor, playerRoom, energy, time,horizontalConn, inventory, 
                inventoryCount,emergencyTripsLeft, objectives[OBJ_LIFT2_ACTIVE]);}

            else if (command == "inspect") {
            handleInspectCommand(playerFloor, playerRoom, energy, time, roomEntities,
                entityCounts[playerFloor-1][playerRoom-1], objectives, score);}

            else if (command == "collect") {
            in >> symbol;
            if (!in) { cout << "Usage: collect <symbol>" << endl; continue; }
            ok = handleCollectCommand(symbol, playerFloor, playerRoom, energy, time, score,roomEntities,
                entityCounts[playerFloor-1][playerRoom-1],inventory, inventoryCount, objectives);
            if (ok && symbol == ENT_EMERGENCY_CARD) emergencyTripsLeft = 3;}

            else if (command == "use") {
            in >> symbol;
            if (!in) { cout << "Usage: use <symbol>" << endl; continue; }
            handleUseCommand(symbol, playerFloor, playerRoom, energy, time, score,
                inventory, inventoryCount, objectives);}

            else if (command == "unlock") {
            string code;
            in >> code;
            if (!in) { cout << "Usage: unlock <code>" << endl; continue; }
            ok = handleUnlockCabinetCommand(code.c_str(), playerFloor, playerRoom,
                objectives, score, roomEntities,entityCounts[playerFloor-1][playerRoom-1]);
            if (ok) applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);}

            else if (command == "map") renderAsciiBuilding(playerFloor, playerRoom);

            else if (command == "objectives") renderObjectivesChecklist(objectives);

            else if (command == "save") {
            if (saveGameStateToFile("out/savegame.txt", playerFloor, playerRoom,energy, time, score, inventory, inventoryCount,
                objectives, emergencyTripsLeft,roomEntities, entityCounts)) cout << "Game saved." << endl;
            else cout << "Save failed." << endl;}

            else if (command == "load") {
            if (loadGameStateFromFile("out/savegame.txt", playerFloor, playerRoom,energy, time, score, inventory, inventoryCount,
                objectives, emergencyTripsLeft,roomEntities, entityCounts)) cout << "Game loaded." << endl;
            else cout << "Load failed." << endl;}

            else if (command == "help") {
            cout << "Commands: " << endl; 
            cout << "move <floor> <room>" << endl;
            cout << "inspect" << endl;
            cout << "collect <symbol>" << endl;
            cout << "use <symbol>" << endl;
            cout << "unlock <code>" << endl;
            cout << "map" << endl;
            cout << "objectives" << endl;
            cout << "save" << endl;
            cout << "load" << endl;
            cout << "help" << endl;
            cout << "quit" << endl; 
            cout << endl << "Map: D-door, W-window, L-locked, #-solid wall, L1-lift 1, L2-lift 2\n";}

            else if (command == "quit") {
            objectives[OBJ_MISSION_FAILED] = true;
            break;}

            else cout << "Unknown command. Type help." << endl;
            
            objectives[OBJ_LIFT2_ACTIVE] = objectives[OBJ_FUSE_INSTALLED] && objectives[OBJ_LIFT_PASS];
            if (!objectives[OBJ_MISSION_WON] && (energy <= 0 || time <= 0)) objectives[OBJ_MISSION_FAILED] = true;
            if (checkEndConditions(energy, time, objectives)) break;
        }



        if (pending != "") addLogEntry(sessionLog, logCount, logCap, pending, playerFloor, playerRoom, energy, time, score);

        if (!objectives[OBJ_MISSION_WON] && energy <= 0) cout << "You ran out of Energy." << endl;
        else if (!objectives[OBJ_MISSION_WON] && time <= 0) cout << "You ran out of Time." << endl;

        writeGameSummaryReport("out/game_summary.txt", score, energy, time,objectives, objectives[OBJ_MISSION_WON]);
        writeSessionLog("out/game_summary.txt", sessionLog, logCount);
        freeLog(sessionLog, logCount, logCap);
        if (objectives[OBJ_MISSION_WON]) cout << "VICTORY! Final score: " << score << endl;
        else cout << "GAME OVER. Final score: " << score << endl;
    }

bool handleMoveCommand(int targetFloor, int targetRoom,
    int& currentFloor, int& currentRoom,int& energy, int& time,
    const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
    const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
    int& emergencyTripsLeft, bool lift2Operational)
    {

        if (currentFloor>NUM_FLOORS || currentFloor<1 || currentRoom<1 || currentRoom>ROOMS_PER_FLOOR)
        {cout << "ERROR: Invalid Parameters"<< endl;
        return false;}

        bool flag;
        char connType;
        int deltaEnergy=0;
        int deltaTime=0;

        flag = isDirectlyConnected(currentFloor, currentRoom, targetFloor, targetRoom, horizontalConn, connType);
        if (flag==false) {cout << "No direct path" << endl; return false;}

        flag=canTraverse(targetFloor, targetRoom, connType, inventory, inventoryCount, emergencyTripsLeft, lift2Operational);
        if (flag==false){
            if (connType==CONN_LOCKED_DOOR) {cout <<"The door is locked. You need the Master Key." << endl; return false;}
            else if (connType == CONN_LIFT2) {cout << "Lift 2 is out of power. Install the Fuse and get the Lift Pass, or use an Emergency Access Card trip." << endl; return false;}
        return false;}
    
        switch (connType) {
        case CONN_DOOR:
        deltaEnergy = COST_MOVE_ORDINARY_ENERGY;
        deltaTime   = COST_MOVE_ORDINARY_TIME;
        if (targetFloor != currentFloor) cout << "You take the stairs to F" << targetFloor << "-R" << targetRoom << endl;
        else cout << "You walk through the door to F" << targetFloor << "-R" << targetRoom << endl;
        break;

        case CONN_LOCKED_DOOR:
        deltaEnergy = COST_MOVE_ORDINARY_ENERGY;
        deltaTime   = COST_MOVE_ORDINARY_TIME;
        cout << "You unlock the door with the Master Key and go through to F"
             << targetFloor << "-R" << targetRoom << endl;
        break;

        case CONN_WINDOW:
        deltaEnergy = COST_MOVE_WINDOW_ENERGY;
        deltaTime   = COST_MOVE_WINDOW_TIME;
        cout << "You climb through the window to F" << targetFloor << "-R" << targetRoom << endl;
        break;

        case CONN_LIFT1:
        case CONN_LIFT2:
        deltaEnergy = COST_MOVE_LIFT_ENERGY;
        deltaTime   = COST_MOVE_LIFT_TIME;
        cout << "You ride the lift to F" << targetFloor
             << "-R" << targetRoom << endl;
        break;

        default:
        cout << "You can't pass." << endl;
        return false;}
        
        if (connType==CONN_LIFT2 && !lift2Operational) emergencyTripsLeft--;

        applyResourceDelta(energy, time, deltaEnergy, deltaTime);

        currentFloor = targetFloor;
        currentRoom = targetRoom;
        return true;
    }


bool handleInspectCommand(int currentFloor, int currentRoom,
    int& energy, int& time,
    const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCount,
    bool objectives[NUM_OBJECTIVES], int& score)
    {
        char item;

        if (currentFloor>NUM_FLOORS || currentFloor<1 || currentRoom<1 || currentRoom>ROOMS_PER_FLOOR || entityCount<0 || entityCount>MAX_ENTITIES_PER_ROOM) 
        {cout << "ERROR: Invalid Parameters"<< endl;
        return false;}

        applyResourceDelta(energy, time, COST_INSPECT_ENERGY, COST_INSPECT_TIME);

        for (int i = 0; i < entityCount; i++) {
        item = roomEntities[currentFloor - 1][currentRoom - 1][i];        
        if (item==ENT_CLUE_4 && objectives[1]==false) {
            objectives[1]=true;
            cout << "You found Clue Digit 4! :O" << endl;
            applyScoreDelta(score, SCORE_CLUE_FOUND);}
        if (item==ENT_CLUE_2 && objectives[2]==false) {
            objectives[2]=true;
            cout << "You found Clue Digit 2! :O" << endl;
            applyScoreDelta(score, SCORE_CLUE_FOUND);}
        if (item==ENT_CLUE_7 && objectives[3]==false) {
            objectives[3]=true;
            cout << "You found Clue Digit 7! :O" << endl;
            applyScoreDelta(score, SCORE_CLUE_FOUND);}
        }

        renderRoomDetails(currentFloor, currentRoom, roomEntities, entityCount);
        return true;
    }

bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,
    int& energy, int& time, int& score,
    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
    int& entityCount, char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
    bool objectives[NUM_OBJECTIVES])
    {
        if (currentFloor>NUM_FLOORS || currentFloor<1 || currentRoom<1 || currentRoom>ROOMS_PER_FLOOR || entityCount<0 || entityCount>MAX_ENTITIES_PER_ROOM) 
        {cout << "ERROR: Invalid Parameters"<< endl;
        return false;}

        char item=itemSymbol;
        int check=-1;

        for (int i=0 ; i<entityCount ; i++){
            if (itemSymbol==roomEntities[currentFloor-1][currentRoom-1][i]) { 
                check=i; 
                break;}
        }
        if (check==-1) {cout << "That is not here" << endl; return false;} 
        else if (item=='!' || item=='~' || item==';') {cout << "Fixed Items cannot be collected" << endl;return false;}
        else if (item=='4' || item=='2' || item=='7') { cout << "A clue digit can only be read, not collected." << endl; return false;}
        else if (item=='^' && !objectives[4]==true) {cout << "The cabinet is still locked." << endl; return false;}
        else if (item==')' || item=='\\' || item=='&') {}
        else {
            if (inventoryCount==MAX_INVENTORY_CAPACITY) {cout << "Inventory full :/" << endl; return false;}
            else addItem(inventory, inventoryCount, item);
        }

        for (int i=check ; i<entityCount-1 ; i++)
        roomEntities[currentFloor-1][currentRoom-1][i] = roomEntities[currentFloor-1][currentRoom-1][i + 1];
        roomEntities[currentFloor-1][currentRoom-1][entityCount-1] = ENT_NONE;
        entityCount--;

        applyResourceDelta(energy,time,COST_ITEM_PICKUP_ENERGY,COST_ITEM_PICKUP_TIME);

        switch (item) {
        case '<':
        objectives[OBJ_MASTER_KEY]=true;
        applyScoreDelta(score,SCORE_KEY_COLLECT);
        cout << "You picked up the Master Key." << endl;
        break;

        case ')':
        applyResourceDelta(energy, time,BONUS_ENERGY_PACK, 0);
        cout << "Energy Pack used: +" << BONUS_ENERGY_PACK << " energy." << endl;
        break;
        
        case '\\':
        applyResourceDelta(energy, time, BONUS_EMERGENCY_TOOLKIT, 0);
        cout << "Emergency Toolkit used: +" << BONUS_EMERGENCY_TOOLKIT << " energy." << endl;
        break;

        case '&':
        applyResourceDelta(energy, time, 0, BONUS_OBSERVATION_TOKEN);
        cout << "Observation Token used: +" << BONUS_OBSERVATION_TOKEN << " time." << endl;
        break;
        
        case '*':
        objectives[OBJ_FUSE_COLLECTED]=true;
        cout << "You picked up the Fuse." << endl;
        break;

        case '(':
        objectives[OBJ_LIFT_PASS]=true;
        applyScoreDelta(score, SCORE_LIFT_PASS);
        cout << "You picked up the Lift Pass." << endl;
        break;

        case '@':
        objectives[OBJ_CAT_CARRIER]=true;
        cout << "You picked up the Cat Carrier." << endl;
        break;

        case '^':
        objectives[OBJ_TRAIN_KEY]=true;
        applyScoreDelta(score, SCORE_TRAIN_KEY);
        cout << "You picked up the Train Key." << endl;
        break;

        case '%':
        cout << "You picked up the Medical Kit." << endl;
        break;

        case '$':
        cout << "You picked up the Emergency Access Card." << endl;
        break;
        
        default:
        break;
    }
    return true;
    }
    

bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
    int& energy, int& time, int& score,
    char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
    bool objectives[NUM_OBJECTIVES])
    {
        if (currentFloor>NUM_FLOORS || currentFloor<1 || currentRoom<1 || currentRoom>ROOMS_PER_FLOOR)
        {cout << "ERROR: Invalid Parameters" << endl;
        return false;}

        if (!hasItem(inventory, inventoryCount, itemSymbol)) {
        cout << "Oh no! You dont have " << getEntityName(itemSymbol) << ":(" << endl;
        return false;}

        bool status;    

        switch (itemSymbol) {
            case '%':
            if (currentFloor!=4 || currentRoom!=1) {
                cout << "Use the Medical Kit in F4-R1, where the passenger is." << endl;
                return false;}
            else if (objectives[OBJ_PASSENGER_RESCUED]==true) {cout << "Passenger is already rescued :D" << endl; return false;}
            else {
                removeItem(inventory, inventoryCount, itemSymbol);
                objectives[OBJ_PASSENGER_RESCUED]=true;
                applyScoreDelta(score,SCORE_RESCUE_PASSENGER);
                cout << "You saved the passenger ^_^ !" << endl;
            }
            break;

            case '@':
            if (currentFloor!=3 || currentRoom!=3) {
                cout << "Use the Cat Carrier in F3-R3, where the cat is" << endl;
                return false;}
            else if (objectives[OBJ_CAT_SECURED]==true) {cout << "Cat is already secured :D" << endl; return false;}
            else {
                removeItem(inventory,inventoryCount,itemSymbol);
                objectives[OBJ_CAT_SECURED]=true;
                applyScoreDelta(score,SCORE_SECURE_CAT);
                cout << "You rescued the cat ^_^ !" << endl;
            }
            break;

            case '*':
            if (currentFloor!=3 || currentRoom!=4) {
                cout << "Install the Fuse at the Control Panel in F3-R4." << endl;
                return false;}
            if (objectives[OBJ_FUSE_INSTALLED]==true) {cout << "Fuse is already installed :D" << endl; return false;}
            status=installFuseControlPanel(inventory, inventoryCount, objectives, score);
            if (!status) {cout << "Fuse cannot be installed!" << endl; return false;}
            else cout << "Fuse installed! Lift 2 can now be powered." << endl;
            break;

            case '^':
            if (currentFloor!=5 || currentRoom!=2) {
                cout << "Use the Train Key at the train in F5-R2" << endl;
                return false;}
            
            if (objectives[OBJ_TRAIN_PREPARED]==true) 
            {cout << "The train is already prepared :D" << endl;
            return false;}

            if (!objectives[OBJ_PASSENGER_RESCUED] || !objectives[OBJ_CAT_SECURED]) {
            cout << "You can't leave without them. Rescue the passenger and the cat first." << endl;
            return false;}

            objectives[OBJ_TRAIN_PREPARED]=true;
            applyScoreDelta(score, SCORE_PREPARE_TRAIN);

            if (objectives[OBJ_PASSENGER_RESCUED] && objectives[OBJ_CAT_SECURED]) {
            objectives[OBJ_MISSION_WON] = true;
            applyScoreDelta(score, SCORE_MISSION_VICTORY);
            cout << "The train is ready. You made it out!" << endl;}
            break;

            default:
            cout << "Uhm. You can not use that." << endl;
            return false;
        }

        applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
        return true;

    }

bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,
    bool objectives[NUM_OBJECTIVES], int& score,
    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
    int& entityCount)
    {
        if (currentFloor>NUM_FLOORS || currentFloor<1 || currentRoom<1 || currentRoom>ROOMS_PER_FLOOR || code==nullptr)
        {cout << "ERROR: Invalid Parameters" << endl;
        return false;}

        if (currentFloor!=5 || currentRoom!=1) {
            cout << "Aw there is no cabinet here :(" << endl; 
            return false;}

        if (objectives[OBJ_CABINET_UNLOCKED]==true){
        cout << "Cabinet already unlocked :D" << endl;
        return false;}

        bool flag=false;
        for (int i=0 ; i<entityCount ; i++)
        if (ENT_CABINET_TRAIN_KEY==roomEntities[4][0][i]) flag=true;
        if (!flag) cout << "The cabinet is empty. There is nothing left to unlock." << endl;

        if (!verifyCabinetCode(code, objectives)) {
        cout << "Wrong code, or you haven't found all the clues yet." << endl;
        return false;}

        objectives[OBJ_CABINET_UNLOCKED] = true;
        applyScoreDelta(score, SCORE_CABINET_UNLOCK);
        cout << "Click! The cabinet opens. Collect the Train Key (^)." << endl;
        return true;
    }


bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES])
    {
        if (energy<=0 || time <=0 || objectives[OBJ_MISSION_FAILED] || objectives[OBJ_MISSION_WON]) return true;
        else return false;
    }
