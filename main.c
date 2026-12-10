#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>
#include <time.h>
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

Bird *createBird(Vector2 position)
{
    Bird *bird = (Bird *)malloc(sizeof(Bird));
    bird->position = position;
    bird->velocity = 0;
    return bird;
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

int main()
{
    int debug_temp = 0;

    srand((unsigned int)time(NULL));

    Screen screen = {600, 800};
    State gameState = MENU;
    Bird *p = createBird((Vector2){screen.width / 2, screen.height / 2});
    Tube tubeArray[5];

    Population *population;
    Bird *birds;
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
            if (IsKeyPressed(KEY_SPACE) && p->velocity > -60)
                jump(p);

            applyGravity(&(p->velocity), dt);
            movePlayer(p, dt);
            moveTubes(tubeArray, 5, dt);
            UpdateTubes(tubeArray, 5, screen);

            BeginDrawing();
            ClearBackground((Color){0, 0, 25, 255});
            DrawRectangle(p->position.x, p->position.y, 50, 50, (Color){255, 255, 0, 255});
            DrawTubes(tubeArray, 5, screen);

            EndDrawing();

            if (checkCollision(tubeArray, 5, p, screen))
                gameState = GAMEOVER;

            break;
        }

        case GAMEOVER:
        {
            if (IsKeyPressed(KEY_ENTER))
            {
                gameState = PLAYING;
                p->position = (Vector2){screen.width / 2, screen.height / 2};
                p->velocity = 0;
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
            if (rede == false)
            {
                rede = true;
                int topology[] = {4, 1};

                population = createPopulation(50, 5, 2, topology, (ACTIVATION[]){RELU, RELU, SIGMOID}, 0.1f, 0.5f);
                birds = malloc(sizeof(Bird) * population->individuals_count);

                for (size_t i = 0; i < population->individuals_count; i++)
                    birds[i] = *createBird((Vector2){screen.width / 2, screen.height / 2});
            }

            // Debug
            if (IsKeyPressed(KEY_ENTER))
            {
                for (size_t i = 0; i < population->individuals_count; i++)
                {
                    forwardNetwork(population->individuals[i].network, (float[]){0.1, 0.75, 1, 0.86, 0.98});
                    Network *n_temp = population->individuals[i].network;
                    debug_temp += n_temp->layers[n_temp->layers_count - 1].neurons[0].output > 0.5 ? 1 : 0;
                }
            }

            BeginDrawing();
            ClearBackground((Color){0, 0, 25, 255});
            DrawText(TextFormat("Quantidade de Individuos que pularam: %i", debug_temp), screen.width / 2 - 100, screen.height / 2 - 10, 20, WHITE);
            EndDrawing();
        }
        }
    }
    free(p);

    CloseWindow();
    return 0;
}