#include <raylib.h>
#include "../include/interface.h"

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