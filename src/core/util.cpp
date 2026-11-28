#include "util.h"
#include <iostream>
#include <iomanip>
using namespace std;
// Primitive helper utilities, clamping, and screen control
int clampInt(int val, int minVal, int maxVal){
    if (val < minVal) return minVal;
    else if (val > maxVal) return maxVal;
    else return val;
}

void trimWhitespace(char* str){
    if (str == nullptr) return;
    if (*str == '\0') return;
    int i;
    for (i = 0; str[i] != '\0'; i++){
    }
    bool flag = true;
    for (int j = i-1; flag ; j--){
        if (str[j] == ' ' || str[j] == '\n' || str[j] == '\t' || str[j] == '\r') str[j] = '\0';
        else flag = false;
        if (j == 0) flag = false;
    }
    flag = true;
    int count = 0;
    for (int j = 0; flag; j++){
        if (str[j] == ' ' || str[j] == '\n' || str[j] == '\t' || str[j] == '\r') count++;
        else flag = false;
    }
    for (int j = count; j <= i; j++){
        str[j-count] = str[j];
    }
}

bool stringEquals(const char* a, const char* b){
    if (a == nullptr && b == nullptr) return true;
    else if (a == nullptr || b == nullptr) return false;
    for (int i = 0;; i++){
        if (a[i] != b[i]) return false;
        if (a[i] == '\0') return true;
    }
}

void printHeader(const char* title){
    const int length = 43;
    if (title == nullptr){
        cout << setfill('=') << setw(length) << "=" << endl << setw(length) << "=" << endl << setfill(' ');
        return;
    }
    cout << setfill('=') << setw(length) << "=" << endl;
    int i;
    for (i = 0; title[i] != '\0'; i++){
    }
    int space = (length - i) / 2;
    space = clampInt(space, 0, length);
    cout << setfill(' ') << setw(space) << " " << title << endl;
    cout << setfill('=') << setw(length) << "=" << endl << setfill(' ');
}

void clearScreen(){
    cout << "\033[2J\033[H";
}