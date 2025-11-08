#pragma comment(linker, "/SUBSYSTEM:CONSOLE")
#include "menu.h"
#include "utils.h"

int main() {
    initializeSystem();
    mainMenu();
    return 0;
}