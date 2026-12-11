#include <raylib.h>
#include "../include/tube.h"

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
