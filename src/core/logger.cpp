#include "logger.h"
#include "util.h"
#include <fstream>
#include <iostream>
using namespace std;
// File persistence for savegame.txt and game_summary.txt using primitive variables

bool saveGameStateToFile(const char* filename,
                         int playerFloor, int playerRoom,
                         int energy, int time, int score,
                         const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                         const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
                         const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                         const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]);

bool loadGameStateFromFile(const char* filename,
                           int& playerFloor, int& playerRoom,
                           int& energy, int& time, int& score,
                           char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                           bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                           char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                           int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]);

void writeGameSummaryReport(const char* filename,
                            int score, int remainingEnergy, int remainingTime,
                            const bool objectives[NUM_OBJECTIVES], bool victory){
                                ofstream file(filename);
                                if (!file){
                                    cerr << "Error: could not write " << filename << endl;
                                    return;
                                }
                                if (victory) file << "Result: VICTORY" << endl;
                                else file << "Result: DEFEAT" << endl;
                                file << "Score: " << score << endl;
                                file << "Remaining Energy: " << remainingEnergy << endl;
                                file << "Remaining Time: " << remainingTime << endl;
                                file << endl << "OBJECTIVES: " << endl;
                                const char* labels [NUM_OBJECTIVES]={"Master Key collected" , "Clue 4 found", "Clue 2 found", "Clue 7 found", "Cabinet unlocked", 
                                                                    "Train Key collected", "Fuse Collected", "Fuse Installed", "Lift Pass collected", "Lift 2 activated", "Passenger rescued", 
                                                                    "Cat Carrier acquired", "Cat secured", "Train prepared", "Mission won", "Mission failed"};
                                const int points [NUM_OBJECTIVES] = {SCORE_KEY_COLLECT, SCORE_CLUE_FOUND, SCORE_CLUE_FOUND, SCORE_CLUE_FOUND, SCORE_CABINET_UNLOCK, SCORE_TRAIN_KEY,
                                                                    0, SCORE_INSTALL_FUSE, SCORE_LIFT_PASS, 0, SCORE_RESCUE_PASSENGER, 0, SCORE_SECURE_CAT, SCORE_PREPARE_TRAIN, SCORE_MISSION_VICTORY, 0};
                                int total = 0;

                                for (int i = 0; i < NUM_OBJECTIVES; i++){
                                    file << labels[i] << ": [";
                                    if (i == 14 && victory){
                                        file << "X]\tScore: " << points[i] << endl;
                                        total += points[i];
                                    }
                                    else if (i == 15 && !victory){
                                        file << "X]\tScore: " << points[i] << endl;
                                        total += points[i];
                                    }
                                    else if (objectives[i]){
                                        file << "X]\tScore: " << points[i] << endl;
                                        total += points[i];
                                    }
                                    else file << " ]" << endl;
                                }


                                file << "\nSESSION AUDIT: \n";
                                file << "Points from objectives: " << total << endl;
                                file << "Final score: " << score << endl;
                                if (total == score) file << "AUDIT: OK" << endl;
                                else{
                                    file << "AUDIT: MISMATCH " << score-total << " POINTS\n";
                                }
                                
                                
                            }