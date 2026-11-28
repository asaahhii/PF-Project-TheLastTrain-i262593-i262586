#include "viewer_iface.h"

const char* getEntityName(char) { return "?"; }
void printHeader(const char*) {}

int main()
{
    renderAsciiBuilding(1, 1);   // bottom-left corner
     // top-right corner
    return 0;
}