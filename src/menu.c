#include "raylib.h"
#include "menu.h"

// Render the welcome screen with the game title and play button.
int DrawWelcomeScreen(void)
{
    DrawText("THE MONSTER", 430, 180, 50, WHITE);

    DrawRectangle(490, 400, 300, 80, PINK);
    DrawText("PLAY", 590, 425, 30, WHITE);

    // Return 1 when the player clicks inside the play button to advance to the next screen.
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        CheckCollisionPointRec(GetMousePosition(),
        (Rectangle){490, 400, 300, 80}))
    {
        return 1;
    }

    return 0;
}