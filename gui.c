#include <stdio.h>
#include <stdlib.h>
#include "gui.h"

void setColor(int code) {
    printf("\033[%dm", code);   // ANSI Colors
}

void drawLine() {
    for(int i=0; i<60; i++) printf("-");
    printf("\n");
}

void header(char title[]) {
    clear();
    drawLine();
    printf("%s\n", title);
    drawLine();
}

void clear() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
