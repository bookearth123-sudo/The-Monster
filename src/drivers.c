#include "raylib.h"
#include "drivers.h"

// Render the driver selection screen and return the confirmed selection.
int DrawDriverSelection(Texture2D drivers[7])
{
    DrawText("CHOOSE YOUR DRIVER", 370, 90, 40, PINK);

    Color cream = {255, 248, 235, 255};

    // Preserve the selected driver between frames.
    static int selectedDriver = 0;

    // Store driver names in the same order as their textures.
    const char *names[7] = {
        "KIMI", "CHARLES", "MAX", "GEORGE",
        "LEWIS", "LANDO", "OSCAR"
    };

    // Generate seven evenly spaced driver cards using a loop.
    for (int i = 0; i < 7; i++)
    {
        int x = 35 + i * 175;

        Rectangle box = {x, 240, 160, 240};

        // Store selections from 1 to 7, reserving 0 for no selection.
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(GetMousePosition(), box))
        {
            selectedDriver = i + 1;
        }

        DrawRectangleRec(box, cream);

        // Render the driver portrait only if its texture is loaded.
        if (drivers[i].id != 0)
        {
            Rectangle source = {
                0, 0,
                (float)drivers[i].width,
                (float)drivers[i].height
            };

            // Crop George's portrait to improve consistency with the other drivers.
            if (i == 3)
            {
                source.x = drivers[i].width * 0.15f;
                source.y = drivers[i].height * 0.05f;
                source.width = drivers[i].width * 0.70f;
                source.height = drivers[i].height * 0.85f;
            }

            Rectangle destination = {
                (float)x + 5,
                245,
                150,
                185
            };

            DrawTexturePro(
                drivers[i],
                source,
                destination,
                (Vector2){0, 0},
                0,
                WHITE
            );
        }

        // Highlight the currently selected driver.
        if (selectedDriver == i + 1)
        {
            DrawRectangleLinesEx(box, 5, PINK);
        }

        // Center each driver's name using its measured text width.
        int textWidth = MeasureText(names[i], 20);

        DrawText(
            names[i],
            x + (160 - textWidth) / 2,
            445,
            20,
            BLACK
        );
    }

    Rectangle continueButton = {490, 550, 300, 70};

    DrawRectangleRec(continueButton, PINK);
    DrawText("CONTINUE", 550, 570, 30, WHITE);

    // Return the confirmed driver selection before advancing.
    if (selectedDriver != 0 &&
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        CheckCollisionPointRec(GetMousePosition(), continueButton))
    {
        return selectedDriver;
    }

    return 0;
}