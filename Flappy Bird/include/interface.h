#ifndef INTERFACE_H
#define INTERFACE_H
#include "bird.h"
#include "tube.h"

void renderGame(const Bird *player, Tube *tubelist, int tubeCount, Screen screen);
void DrawBird(const Bird *player, unsigned char alpha);
void DrawTubes(Tube *tubelist, int tubeCount, Screen screen);

#endif
