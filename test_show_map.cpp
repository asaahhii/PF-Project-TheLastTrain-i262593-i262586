#include <iostream>
#include "level.h"
#include "physics.h"
using namespace std;

int main() {
    char conn[NUM_FLOORS][ROOMS_PER_FLOOR - 1];
    char ent[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];
    int cnt[NUM_FLOORS][ROOMS_PER_FLOOR] = {};

    if (!loadBuildingMap("data/building.txt", conn, ent, cnt)) {
        cout << "Map load FAILED" << endl;
        return 1;
    }
    cout << "Map load OK\n\n=== Horizontal connections (R1-R2, R2-R3, R3-R4) ===\n";
    for (int f = NUM_FLOORS; f >= 1; f--) {
        cout << "F" << f << ": ";
        for (int c = 0; c < ROOMS_PER_FLOOR - 1; c++) {
            char t = conn[f - 1][c];
            cout << (t == ' ' ? '-' : t) << "  ";
        }
        cout << endl;
    }
    cout << "\n=== Entities per room ===\n";
    for (int f = NUM_FLOORS; f >= 1; f--)
        for (int r = 1; r <= ROOMS_PER_FLOOR; r++) {
            cout << "F" << f << "-R" << r << " (" << cnt[f - 1][r - 1] << "): ";
            for (int e = 0; e < cnt[f - 1][r - 1]; e++) cout << ent[f - 1][r - 1][e] << ' ';
            cout << endl;
        }
    cout << "\n=== Starting room validation ===\n";
    int tests[][2] = {{1,1},{4,2},{3,1},{3,3},{3,4},{9,9}};
    for (auto& t : tests)
        cout << "F" << t[0] << "-R" << t[1] << ": "
             << (validateStartingRoom(t[0], t[1], conn) ? "VALID" : "REJECTED") << endl;
    return 0;
}