#include "raylib.h"
#include "teams.h"

// Render the team selection screen and return the confirmed selection.
int DrawTeamSelection(Texture2D teams[4])
{
    DrawText("CHOOSE YOUR TEAM", 400, 100, 40, PINK);

    Color cream = {255, 248, 235, 255};

    // Preserve the selected team between frames.
    static int selectedTeam = 0;

    // Store team names in the same order as their textures.
    const char *names[4] = {
        "FERRARI",
        "MERCEDES",
        "RED BULL",
        "MCLAREN"
    };

    // Generate four evenly spaced team cards using a loop.
    for (int i = 0; i < 4; i++)
    {
        int x = 120 + i * 270;

        Rectangle box = {x, 260, 230, 230};

        // Store selections from 1 to 4, reserving 0 for no selection.
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(GetMousePosition(), box))
        {
            selectedTeam = i + 1;
        }

        DrawRectangleRec(box, cream);

        // Render the team image only if its texture is loaded.
        if (teams[i].id != 0)
        {
            Rectangle source = {
                0, 0,
                (float)teams[i].width,
                (float)teams[i].height
            };

            Rectangle destination = {
                (float)x + 10,
                270,
                210,
                180
            };

            DrawTexturePro(
                teams[i],
                source,
                destination,
                (Vector2){0, 0},
                0,
                WHITE
            );
        }

        // Highlight the currently selected team.
        if (selectedTeam == i + 1)
        {
            DrawRectangleLinesEx(box, 5, PINK);
        }

        // Center each team name using its measured text width.
        int textWidth = MeasureText(names[i], 20);

        DrawText(
            names[i],
            x + (230 - textWidth) / 2,
            460,
            20,
            BLACK
        );
    }

    Rectangle continueButton = {490, 550, 300, 70};

    DrawRectangleRec(continueButton, PINK);
    DrawText("CONTINUE", 550, 570, 30, WHITE);

    // Return the confirmed team selection before entering the race.
    if (selectedTeam != 0 &&
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        CheckCollisionPointRec(GetMousePosition(), continueButton))
    {
        return selectedTeam;
    }

    return 0;
}