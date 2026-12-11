#include "../include/bird.h"
#include "../include/logic.h"

Bird createBird(Vector2 position)
{
    return (Bird){
        .position = position,
        .velocity = 0.0f,
        .alive = true,
        .score = 0,
        .survival_time = 0.0f};
}

void updateBird(Bird *bird, float dt, bool should_jump)
{
    if (!bird->alive)
        return;

    if (should_jump && bird->velocity > -60.0f)
        jump(bird);

    applyGravity(&bird->velocity, dt);
    movePlayer(bird, dt);

    bird->survival_time += dt;
}