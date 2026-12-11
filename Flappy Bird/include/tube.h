#ifndef TUBE_H
#define TUBE_H
#include "screen.h"

typedef struct Tube
{
    int posX;
    int posY[2];
    int width;
} Tube;

void UpdateTubes(Tube *tubelist, int tubeCount, Screen screen);
void inicializeTubes(Tube *tubelist, int tubeCount, Screen screen, int width);
#endif
