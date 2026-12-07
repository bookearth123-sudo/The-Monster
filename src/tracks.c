#include "raylib.h"
#include "tracks.h"

// Render the track selection screen and return the confirmed selection.
int DrawTrackSelection(Texture2D track1, Texture2D track2,
                       Texture2D track3)
{
    DrawText("CHOOSE YOUR TRACK", 380, 100, 40, PINK);

    Color cream = {255, 248, 235, 255};

    Rectangle box1 = {180, 280, 250, 180};
    Rectangle box2 = {515, 280, 250, 180};
    Rectangle box3 = {850, 280, 250, 180};

    // Preserve the selected track between frames.
    static int selectedTrack = 0;

    // Determine the selected track using mouse collision detection.
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        Vector2 mouse = GetMousePosition();

        if (CheckCollisionPointRec(mouse, box1))
            selectedTrack = 1;
        else if (CheckCollisionPointRec(mouse, box2))
            selectedTrack = 2;
        else if (CheckCollisionPointRec(mouse, box3))
            selectedTrack = 3;
    }

    DrawRectangleRec(box1, cream);
    DrawRectangleRec(box2, cream);
    DrawRectangleRec(box3, cream);

    // Fit each texture within 210 by 125 pixels while preserving its aspect ratio.
    float scale1 = 210.0f / track1.width;
    float scale2 = 210.0f / track2.width;
    float scale3 = 210.0f / track3.width;

    if (track1.height * scale1 > 125)
        scale1 = 125.0f / track1.height;

    if (track2.height * scale2 > 125)
        scale2 = 125.0f / track2.height;

    if (track3.height * scale3 > 125)
        scale3 = 125.0f / track3.height;

    // Center each texture by subtracting half of its scaled dimensions.
    DrawTextureEx(track1,
        (Vector2){305 - track1.width * scale1 / 2,
                  350 - track1.height * scale1 / 2},
        0, scale1, WHITE);

    DrawTextureEx(track2,
        (Vector2){640 - track2.width * scale2 / 2,
                  350 - track2.height * scale2 / 2},
        0, scale2, WHITE);

    DrawTextureEx(track3,
        (Vector2){975 - track3.width * scale3 / 2,
                  350 - track3.height * scale3 / 2},
        0, scale3, WHITE);

    // Highlight the current selection to provide visual feedback.
    if (selectedTrack == 1)
        DrawRectangleLinesEx(box1, 5, PINK);
    else if (selectedTrack == 2)
        DrawRectangleLinesEx(box2, 5, PINK);
    else if (selectedTrack == 3)
        DrawRectangleLinesEx(box3, 5, PINK);

    DrawText("TRACK 1", 245, 475, 25, WHITE);
    DrawText("TRACK 2", 580, 475, 25, WHITE);
    DrawText("TRACK 3", 915, 475, 25, WHITE);

    Rectangle continueButton = {490, 550, 300, 70};

    DrawRectangleRec(continueButton, PINK);
    DrawText("CONTINUE", 550, 570, 30, WHITE);

    // Return the confirmed track selection before advancing.
    if (selectedTrack != 0 &&
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        CheckCollisionPointRec(GetMousePosition(), continueButton))
    {
        return selectedTrack;
    }

    return 0;
}