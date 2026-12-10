#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>
#include <time.h>
#include <float.h>
#include "neural.h"

bool rede = false;

const float gravity = 600.0f;

typedef enum
{
    MENU,
    PLAYING,
    GAMEOVER,
    IA_PLAYING
} State;

typedef struct Bird
{
    Vector2 position;
    float velocity;
    bool alive;
    unsigned int score;
    float survival_time;
} Bird;

typedef struct Tube
{
    int posX;
    int posY[2];
    int width;
} Tube;

typedef struct Screen
{
    int height;
    int width;
} Screen;

void movePlayer(Bird *player, float dt)
{
    player->position.y += player->velocity * dt;
}

void applyGravity(float *velocity, float dt)
{
    *velocity += gravity * dt;
}

Bird createBird(Vector2 position)
{
    return (Bird){
        .position = position,
        .velocity = 0.0f,
        .alive = true,
        .score = 0,
        .survival_time = 0.0f};
}

void DrawTubes(Tube *tubelist, int tubeCount, Screen screen)
{
    for (int i = 0; i < tubeCount; i++)
    {
        if (tubelist[i].posX < screen.width && tubelist[i].posX + tubelist[i].width > 0)
        {
            DrawRectangle(tubelist[i].posX, 0, tubelist[i].width, tubelist[i].posY[0], GREEN);
            DrawRectangle(tubelist[i].posX, tubelist[i].posY[1], tubelist[i].width, screen.height - tubelist[i].posY[1], GREEN);
        }
    }
}

void inicializeTubes(Tube *tubelist, int tubeCount, Screen screen, int width)
{
    for (int i = 0; i < tubeCount; i++)
    {
        tubelist[i].posX = screen.width + (i * 200);
        tubelist[i].posY[0] = GetRandomValue(50, screen.height / 2);
        tubelist[i].posY[1] = tubelist[i].posY[0] + 150;
        tubelist[i].width = width;
    }
}

void UpdateTubes(Tube *tubelist, int tubeCount, Screen screen)
{
    for (int i = 0; i < tubeCount; i++)
    {
        if (tubelist[i].posX < -tubelist[i].width)
        {
            tubelist[i].posX += tubeCount * 200.0f + 200;

            tubelist[i].posY[0] = GetRandomValue(50, screen.height / 2);
            tubelist[i].posY[1] = tubelist[i].posY[0] + 150;
        }
    }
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

void DrawBird(const Bird *player, unsigned char alpha)
{
    DrawRectangle(player->position.x, player->position.y, 50, 50, (Color){255, 0, 0, alpha});
}

void renderGame(const Bird *player, Tube *tubelist, int tubeCount, Screen screen)
{
    BeginDrawing();

    ClearBackground((Color){0, 0, 25, 255});
    DrawTubes(tubelist, tubeCount, screen);
    DrawBird(player, 255);

    EndDrawing();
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

void updateEnvironment(Tube *tubes, int tube_count,
                       Screen screen, float dt)
{
    moveTubes(tubes, tube_count, dt);
    UpdateTubes(tubes, tube_count, screen);
}

int main()
{
    srand((unsigned int)time(NULL));

    Screen screen = {600, 800};
    State gameState = MENU;
    Bird p = createBird((Vector2){screen.width / 2.0f, screen.height / 2.0f});
    Tube tubeArray[5];

    Population *population = NULL;
    Bird *birds = NULL;
    float (*inputs)[5] = NULL;
    size_t best_index = 0;
    float best_fitness = -FLT_MAX;

    inicializeTubes(tubeArray, 5, screen, 50);

    InitWindow(screen.width, screen.height, "Flappy Bird IA");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        switch (gameState)
        {
        case MENU:
        {
            Rectangle buttonPlay = {screen.width / 2 - 100, screen.height / 2 - 25, 200, 50};
            Rectangle buttonPlayIA = {screen.width / 2 - 100, screen.height / 2 - 100, 200, 50};
            Rectangle buttonExit = {screen.width / 2 - 100, screen.height / 2 + 50, 200, 50};

            if (CheckCollisionPointRec(GetMousePosition(), buttonPlay) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                gameState = PLAYING;
            if (CheckCollisionPointRec(GetMousePosition(), buttonExit) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                CloseWindow();
            if (CheckCollisionPointRec(GetMousePosition(), buttonPlayIA) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                gameState = IA_PLAYING;

            BeginDrawing();
            ClearBackground((Color){0, 0, 25, 255});
            DrawRectangleRec(buttonPlay, (Color){0, 255, 0, 255});
            DrawText("Play", screen.width / 2 - 20, screen.height / 2 - 10, 20, BLACK);

            DrawRectangleRec(buttonPlayIA, (Color){0, 255, 0, 255});
            DrawText("Play IA", screen.width / 2 - 40, screen.height / 2 - 85, 20, BLACK);

            DrawRectangleRec(buttonExit, (Color){255, 0, 0, 255});
            DrawText("Exit", screen.width / 2 - 20, screen.height / 2 + 65, 20, BLACK);
            EndDrawing();
            break;
        }

        case PLAYING:
        {
            float dt = GetFrameTime();

            updateEnvironment(tubeArray, 5, screen, dt);

            updateBird(&p, dt, IsKeyPressed(KEY_SPACE));

            if (checkCollision(tubeArray, 5, &p, screen))
            {
                p.alive = false;
                gameState = GAMEOVER;
            }

            renderGame(&p, tubeArray, 5, screen);

            break;
        }

        case GAMEOVER:
        {
            if (IsKeyPressed(KEY_ENTER))
            {
                gameState = PLAYING;
                p.position = (Vector2){screen.width / 2, screen.height / 2};
                p.velocity = 0;
                inicializeTubes(tubeArray, 5, screen, 50);
            }

            BeginDrawing();
            ClearBackground((Color){0, 0, 25, 255});
            DrawText("Game Over! Press ENTER to restart", screen.width / 2 - 150, screen.height / 2, 20, WHITE);
            EndDrawing();
            break;
        }

        case IA_PLAYING:
        {
            float dt = GetFrameTime();

            updateEnvironment(tubeArray, 5, screen, dt);

            unsigned int alive_count = 0;

            if (!rede)
            {
                unsigned int individuals_count = 50000;
                unsigned int topology[] = {4, 1};
                ACTIVATION activations[] = {RELU, SIGMOID};

                population = createPopulation(individuals_count, 5, 2, topology, activations, 0.1f, 0.5f);

                if (population == NULL)
                    return EXIT_FAILURE;

                best_index = population->individuals_count;

                birds = malloc(sizeof(*birds) * individuals_count);
                inputs = malloc(sizeof(*inputs) * individuals_count);

                if (birds == NULL || inputs == NULL)
                {
                    free(birds);
                    free(inputs);
                    freePopulation(population);
                    CloseWindow();

                    return EXIT_FAILURE;
                }

                for (size_t i = 0; i < individuals_count; i++)
                    birds[i] = createBird((Vector2){screen.width / 2.0f, screen.height / 2.0f});

                inicializeTubes(tubeArray, 5, screen, 50);

                rede = true;
            }

            for (size_t i = 0; i < population->individuals_count; i++)
            {
                if (!birds[i].alive)
                    continue;

                bool should_jump = false;

                if (getInputs(&birds[i], tubeArray, 5, inputs[i]))
                {
                    Network *network = population->individuals[i].network;

                    forwardNetwork(network, inputs[i]);

                    float output = network->layers[network->layers_count - 1].neurons[0].output;

                    should_jump = output > 0.5f;
                }

                updateBird(&birds[i], dt, should_jump);

                if (checkCollision(tubeArray, 5, &birds[i], screen))
                {
                    birds[i].alive = false;

                    population->individuals[i].fitness =
                        birds[i].survival_time;
                }
                else
                {
                    alive_count++;

                    population->individuals[i].fitness = birds[i].survival_time;

                    if (population->individuals[i].fitness > best_fitness)
                    {
                        best_fitness = population->individuals[i].fitness;
                        best_index = i;
                    }
                }
            }

            BeginDrawing();
            ClearBackground((Color){0, 0, 25, 255});

            DrawTubes(tubeArray, 5, screen);

            for (size_t i = 0; i < population->individuals_count; i++)
                if (birds[i].alive && i != best_index)
                    DrawBird(&birds[i], 60);

            if (best_index < population->individuals_count)
                if (birds[best_index].alive)
                    DrawBird(&birds[best_index], 255);

            DrawText(TextFormat("Vivos: %u", alive_count), 10, 10, 20, WHITE);

            EndDrawing();

            if (alive_count == 0)
            {
                // Finalizar geração.
                // Selecionar indivíduos.
                // Realizar crossover.
                // Aplicar mutações.
                // Reiniciar população e canos.
            }
        }
        }
    }

    free(birds);
    free(inputs);
    freePopulation(population);

    CloseWindow();
    return 0;
}