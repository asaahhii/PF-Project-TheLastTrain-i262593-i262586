#include "viewer_iface.h"
#include "util.h"
#include "level.h"
#include <iostream>

using namespace std;

// Terminal UI and dashboard rendering using primitive parameters

void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES])
{
    cout << "==== OBJECTIVES ====" << endl;

    const char* labels [NUM_OBJECTIVES]={"Master Key collected" , "Clue 4 found", "Clue 2 found", "Clue 7 found", "Cabinet unlocked", 
        "Train Key collected", "Fuse Collected", "Fuse Installed", "Lift Pass collected", "Lift 2 activated", "Passengar rescued", 
        "Cat Carrier acquired", "Cat secured", "Train prepared", "Mission won", "Mission failed"};
    
    for(int i=0 ; i<NUM_OBJECTIVES ; i++)
    {
        if (objectives[i]==true) cout << "[O]" << labels[i] << endl;
        else cout << "[X]"<< labels[i] << endl;
    }

}

void renderRoomDetails(int floor, int room, 
    const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCount)
{
    if (room<1 || room>ROOMS_PER_FLOOR || floor<1 || floor>NUM_FLOORS) return;
    cout << "====Floor: " << floor << " Room: " << room << "====" << endl;

    if (entityCount==0) {cout << "Hmph disappointing. Nothing to see here -_-" << endl; return;}
    cout << "OH (°ㅁ°)! You see:" << endl;
    for (int i=0 ; i<entityCount ; i++)
    {

        cout << roomEntities[floor-1][room-1][i] << " " << getEntityName(roomEntities[floor-1][room-1][i]) << endl;
    }
}

void renderDashboard(int playerFloor, int playerRoom, int energy, int time, int score, 
    const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,int emergencyTripsLeft)
{
    
    printHeader("STATUS");
    cout << endl << "Location: "<< "F" << playerFloor << "-R" << playerRoom << endl;
    cout << "Energy: " << energy << "/" << MAX_ENERGY << endl;
    cout << "Time: " << time << "/" << MAX_TIME << endl;
    cout << "Score: " << score << endl;
    cout << "Inventory: ";
    if (inventoryCount == 0) cout << "(empty)" << endl;
    else {
        for (int i=0 ; i<inventoryCount ; i++) 
        cout << inventory[i] << " " << getEntityName(inventory[i]) << " ";
        cout << endl;
        }
    cout << "Emergency trips left: " << emergencyTripsLeft << endl;
}

void renderAsciiBuilding (int playerFloor, int playerRoom)
{
    for (int f=NUM_FLOORS ; f>=1 ; f--)
    { cout << "F" << f << "  ";
        for (int r=1 ; r<=ROOMS_PER_FLOOR ; r++)
        {
            if (f==playerFloor && r==playerRoom) cout << "[ P ]";
            else cout << "[   ]";
            if ((f==5 && r==1) || (f==5 && r==2) || (f==2 && r==1) || (f==3 && r==3) || (f==2 && r==3) || (f==1 && r==3) || (f==4 && r==3)) cout << " D  ";
            if ((f==5 && r==3) || (f==4 && r==1) || (f==3 && r==2) || (f==1 && r==1)) cout << " W  ";
            if (f==4 && r==2) cout << " #  ";
            if (f==3 && r==1) cout << " L  ";
            if ((f==2 && r==2) || (f==1 && r==2)) cout << " L1 ";
        }
        cout << endl;
    }
    cout << "     R1       R2        R3      R4     " << endl;
}
