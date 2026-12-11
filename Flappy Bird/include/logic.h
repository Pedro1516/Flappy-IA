#ifndef LOGIC_H
#define LOGIC_H
#include "bird.h"
#include "tube.h"
#include "interface.h"

void updateEnvironment(Tube *tubes, int tube_count, Screen screen, float dt);
bool getInputs(const Bird *bird, const Tube *tubes, int tube_count, float inputs[5]);
void jump(Bird *player);
bool checkCollision(Tube *tubelist, int tubeCount, Bird *player, Screen screen);
void moveTubes(Tube *tubelist, int tubeCount, float dt);
void UpdateTubes(Tube *tubelist, int tubeCount, Screen screen);
void inicializeTubes(Tube *tubelist, int tubeCount, Screen screen, int width);
void applyGravity(float *velocity, float dt);
void movePlayer(Bird *player, float dt);

#endif
