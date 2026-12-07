#ifndef RACE_H
#define RACE_H

#include "raylib.h"

void DrawRace(
    Texture2D cars[5],
    Texture2D track,
    int selectedCar,
    int selectedTire,
    int selectedTrack,
    int selectedDriver,
    int selectedTeam
);

#endif
