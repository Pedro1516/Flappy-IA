#include "../include/logic.h"
#include <float.h>
#include <stdlib.h>

static const float gravity = 600.0f;

void movePlayer(Bird *player, float dt)
{
    player->position.y += player->velocity * dt;
}

void applyGravity(float *velocity, float dt)
{
    *velocity += gravity * dt;
}

void moveTubes(Tube *tubelist, int tubeCount, float dt)
{
    for (int i = 0; i < tubeCount; i++)
    {
        tubelist[i].posX -= 120.0f * dt;
    }
}

bool checkCollision(Tube *tubelist, int tubeCount, Bird *player, Screen screen)
{
    Rectangle bird = {player->position.x, player->position.y, 50, 50};

    for (int i = 0; i < tubeCount; i++)
    {
        Tube *tube = &tubelist[i];

        if (tube->posX > screen.width || tube->posX + tube->width < 0)
            continue;

        Rectangle top = {tube->posX, 0, tube->width, tube->posY[0]};
        Rectangle bottom = {tube->posX, tube->posY[1], tube->width, screen.height - tube->posY[1]};

        if (CheckCollisionRecs(top, bird) || CheckCollisionRecs(bottom, bird))
            return true;

        if (bird.y < 0 || bird.y + bird.height > screen.height)
            return true;
    }

    return false;
}

void jump(Bird *player)
{
    player->velocity -= 260;
}

bool getInputs(const Bird *bird, const Tube *tubes, int tube_count, float inputs[5])
{
    const Tube *next_tube = NULL;
    float min_distance = FLT_MAX;

    for (int i = 0; i < tube_count; i++)
    {
        float distance = tubes[i].posX - bird->position.x;

        if (distance >= 0 && distance < min_distance)
        {
            min_distance = distance;
            next_tube = &tubes[i];
        }
    }

    if (next_tube == NULL)
        return false;

    inputs[0] = bird->velocity;
    inputs[1] = bird->position.y;
    inputs[2] = min_distance;
    inputs[3] = next_tube->posY[0];
    inputs[4] = next_tube->posY[1];

    return true;
}

void updateEnvironment(Tube *tubes, int tube_count, Screen screen, float dt)
{
    moveTubes(tubes, tube_count, dt);
    UpdateTubes(tubes, tube_count, screen);
}
