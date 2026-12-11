#ifndef BIRD_H
#define BIRD_H

#include <raylib.h>
#include <stdbool.h>

typedef struct Bird
{
    Vector2 position;
    float velocity;
    bool alive;
    unsigned int score;
    float survival_time;
} Bird;

Bird createBird(Vector2 position);
void updateBird(Bird *bird, float dt, bool should_jump);

#endif