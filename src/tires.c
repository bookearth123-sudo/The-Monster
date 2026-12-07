#include "raylib.h"
#include "tires.h"

// Render the tire selection screen with three compound options.
int DrawTireSelection(void)
{
    DrawText("CHOOSE YOUR TIRES", 380, 100, 40, PINK);

    Color cream = {255, 248, 235, 255};

    Rectangle soft = {180, 280, 250, 180};
    Rectangle medium = {515, 280, 250, 180};
    Rectangle hard = {850, 280, 250, 180};

    // Preserve the selected tire compound between frames.
    static int selectedTire = 0;

    // Determine the selected compound using mouse collision detection.
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        Vector2 mouse = GetMousePosition();

        if (CheckCollisionPointRec(mouse, soft))
            selectedTire = 1;
        else if (CheckCollisionPointRec(mouse, medium))
            selectedTire = 2;
        else if (CheckCollisionPointRec(mouse, hard))
            selectedTire = 3;
    }

    DrawRectangleRec(soft, cream);
    DrawRectangleRec(medium, cream);
    DrawRectangleRec(hard, cream);

    // Highlight the current selection to provide visual feedback.
    if (selectedTire == 1)
        DrawRectangleLinesEx(soft, 5, PINK);
    else if (selectedTire == 2)
        DrawRectangleLinesEx(medium, 5, PINK);
    else if (selectedTire == 3)
        DrawRectangleLinesEx(hard, 5, PINK);

    // Represent F1 tire compounds using their corresponding colors.
    DrawRing((Vector2){305, 355}, 38, 55, 0, 360, 60, RED);
    DrawRing((Vector2){640, 355}, 38, 55, 0, 360, 60, YELLOW);
    DrawRing((Vector2){975, 355}, 38, 55, 0, 360, 60, WHITE);

    DrawCircle(305, 355, 34, DARKGRAY);
    DrawCircle(640, 355, 34, DARKGRAY);
    DrawCircle(975, 355, 34, DARKGRAY);

    DrawText("SOFT", 270, 410, 25, RED);
    DrawText("MEDIUM", 590, 410, 25, BLACK);
    DrawText("HARD", 940, 410, 25, BLACK);

    Rectangle continueButton = {490, 540, 300, 70};

    DrawRectangleRec(continueButton, PINK);
    DrawText("CONTINUE", 550, 560, 30, WHITE);

    // Return the confirmed compound for use in the race.
    if (selectedTire != 0 &&
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        CheckCollisionPointRec(GetMousePosition(), continueButton))
    {
        return selectedTire;
    }

    return 0;
}