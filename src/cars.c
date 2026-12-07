#include "raylib.h"
#include "cars.h"

// Render the car selection screen and return the confirmed selection.
int DrawCarSelection(Texture2D car1, Texture2D car2,
                     Texture2D car3, Texture2D car4,
                     Texture2D car5)
{
    DrawText("CHOOSE YOUR CAR", 400, 80, 40, PINK);

    Color cream = {255, 248, 235, 255};

    // Preserve the selected car between frames.
    static int selectedCar = 0;

    Rectangle box1 = {100, 250, 180, 100};
    Rectangle box2 = {325, 250, 180, 100};
    Rectangle box3 = {550, 250, 180, 100};
    Rectangle box4 = {775, 250, 180, 100};
    Rectangle box5 = {1000, 250, 180, 100};

    // Determine the selected car by checking the mouse position against each box.
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        Vector2 mouse = GetMousePosition();

        if (CheckCollisionPointRec(mouse, box1))
            selectedCar = 1;
        else if (CheckCollisionPointRec(mouse, box2))
            selectedCar = 2;
        else if (CheckCollisionPointRec(mouse, box3))
            selectedCar = 3;
        else if (CheckCollisionPointRec(mouse, box4))
            selectedCar = 4;
        else if (CheckCollisionPointRec(mouse, box5))
            selectedCar = 5;
    }

    DrawRectangleRec(box1, cream);
    DrawRectangleRec(box2, cream);
    DrawRectangleRec(box3, cream);
    DrawRectangleRec(box4, cream);
    DrawRectangleRec(box5, cream);

    // Provide visual feedback by highlighting the current selection.
    if (selectedCar == 1)
        DrawRectangleLinesEx(box1, 5, PINK);
    else if (selectedCar == 2)
        DrawRectangleLinesEx(box2, 5, PINK);
    else if (selectedCar == 3)
        DrawRectangleLinesEx(box3, 5, PINK);
    else if (selectedCar == 4)
        DrawRectangleLinesEx(box4, 5, PINK);
    else if (selectedCar == 5)
        DrawRectangleLinesEx(box5, 5, PINK);

    // Preserve the original aspect ratio of each car texture.
    float carHeight = 140;
    float carWidth1 = carHeight * car1.width / car1.height;
    float carWidth2 = carHeight * car2.width / car2.height;
    float carWidth3 = carHeight * car3.width / car3.height;
    float carWidth4 = carHeight * car4.width / car4.height;
    float carWidth5 = carHeight * car5.width / car5.height;

    // Rotate each texture 90 degrees around its center for horizontal display.
    DrawTexturePro(car1,
        (Rectangle){0, 0, car1.width, car1.height},
        (Rectangle){190, 300, carWidth1, carHeight},
        (Vector2){carWidth1/2, carHeight/2}, 90, WHITE);

    DrawTexturePro(car2,
        (Rectangle){0, 0, car2.width, car2.height},
        (Rectangle){415, 300, carWidth2, carHeight},
        (Vector2){carWidth2/2, carHeight/2}, 90, WHITE);

    DrawTexturePro(car3,
        (Rectangle){0, 0, car3.width, car3.height},
        (Rectangle){640, 300, carWidth3, carHeight},
        (Vector2){carWidth3/2, carHeight/2}, 90, WHITE);

    DrawTexturePro(car4,
        (Rectangle){0, 0, car4.width, car4.height},
        (Rectangle){865, 300, carWidth4, carHeight},
        (Vector2){carWidth4/2, carHeight/2}, 90, WHITE);

    DrawTexturePro(car5,
        (Rectangle){0, 0, car5.width, car5.height},
        (Rectangle){1090, 300, carWidth5, carHeight},
        (Vector2){carWidth5/2, carHeight/2}, 90, WHITE);

    DrawText("BLUE", 145, 380, 25, BLUE);
    DrawText("RED", 385, 380, 25, RED);
    DrawText("WHITE", 595, 380, 25, WHITE);
    DrawText("BLACK", 815, 380, 25, LIGHTGRAY);
    DrawText("YELLOW", 1030, 380, 25, YELLOW);

    Rectangle continueButton = {490, 520, 300, 70};

    DrawRectangleRec(continueButton, PINK);
    DrawText("CONTINUE", 550, 540, 30, WHITE);

    // Require a valid selection before advancing to the next screen.
    if (selectedCar != 0 &&
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        CheckCollisionPointRec(GetMousePosition(), continueButton))
    {
        return selectedCar;
    }

    return 0;
}