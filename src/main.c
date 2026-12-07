#include "raylib.h"
#include "menu.h"
#include "cars.h"
#include "tires.h"
#include "tracks.h"
#include "drivers.h"
#include "teams.h"
#include "race.h"
#include "audio.h"

int main(void)
{
    // Initialize the game window and target frame rate.
    const int width = 1280;
    const int height = 720;

    InitWindow(width, height, "The Monster");
    SetTargetFPS(60);

    InitGameAudio();

    Music menuMusic = {0};
    bool musicReady = false;

    // Load menu music while allowing gameplay if audio is unavailable.
    if (IsAudioDeviceReady())
    {
        menuMusic = LoadMusicStream("resources/menu_music.mp3");
        musicReady = IsMusicValid(menuMusic);

        if (musicReady)
        {
            menuMusic.looping = true;
            SetMusicVolume(menuMusic, 0.35f);
            PlayMusicStream(menuMusic);
        }
    }

    // Load car textures and organize them into an array.
    Texture2D car1 = LoadTexture("resources/pitstop_car_4_right.png");
    Texture2D car2 = LoadTexture("resources/pitstop_car_1.png");
    Texture2D car3 = LoadTexture("resources/pitstop_car_2_left.png");
    Texture2D car4 = LoadTexture("resources/pitstop_car_3.png");
    Texture2D car5 = LoadTexture("resources/pitstop_car_5_left.png");

    Texture2D cars[5] = {
        car1, car2, car3, car4, car5
    };

    // Load textures for the remaining selection screens.
    Texture2D track1 = LoadTexture("resources/track1.png");
    Texture2D track2 = LoadTexture("resources/track2.png");
    Texture2D track3 = LoadTexture("resources/track3.png");

    Texture2D tracks[3] = {
        track1, track2, track3
    };

    Texture2D drivers[7] = {
        LoadTexture("resources/kimi.png"),
        LoadTexture("resources/charles.png"),
        LoadTexture("resources/max.png"),
        LoadTexture("resources/george.png"),
        LoadTexture("resources/lewis.png"),
        LoadTexture("resources/lando.png"),
        LoadTexture("resources/oscar.png")
    };

    Texture2D teams[4] = {
        LoadTexture("resources/ferrari.png"),
        LoadTexture("resources/mercedes.png"),
        LoadTexture("resources/redbull.png"),
        LoadTexture("resources/mclaren.png")
    };

    // Store the player's selections for use during the race.
    int selectedCar = 0;
    int selectedTire = 0;
    int selectedTrack = 0;
    int selectedDriver = 0;
    int selectedTeam = 0;

    // Screen states range from 0 (welcome menu) to 6 (race).
    int screen = 0;

    // Main game loop: process input, update audio, and render each frame.
    while (!WindowShouldClose())
    {
        if (musicReady && screen < 6)
        {
            UpdateMusicStream(menuMusic);
        }

        BeginDrawing();

        ClearBackground(BLACK);

        if (screen < 6 &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            PlayClickSound();
        }

        // Manage screen transitions based on player input.
        if (screen == 0)
        {
            if (DrawWelcomeScreen() == 1)
            {
                screen = 1;
            }
        }
        else if (screen == 1)
        {
            int choice = DrawCarSelection(
                car1, car2, car3, car4, car5
            );

            // Convert menu choices to zero-based array indices.
            if (choice > 0)
            {
                selectedCar = choice - 1;
                screen = 2;
            }
        }
        else if (screen == 2)
        {
            int choice = DrawTireSelection();

            if (choice > 0)
            {
                selectedTire = choice - 1;
                screen = 3;
            }
        }
        else if (screen == 3)
        {
            int choice = DrawTrackSelection(
                track1, track2, track3
            );

            if (choice > 0)
            {
                selectedTrack = choice - 1;
                screen = 4;
            }
        }
        else if (screen == 4)
        {
            int choice = DrawDriverSelection(drivers);

            if (choice > 0)
            {
                selectedDriver = choice - 1;
                screen = 5;
            }
        }
        else if (screen == 5)
        {
            int choice = DrawTeamSelection(teams);

            if (choice > 0)
            {
                selectedTeam = choice - 1;

                // Stop menu music before entering the race.
                if (musicReady)
                {
                    StopMusicStream(menuMusic);
                }

                screen = 6;
            }
        }
        else if (screen == 6)
        {
            // Pass the selected configuration to the race function.
            DrawRace(
                cars,
                tracks[selectedTrack],
                selectedCar,
                selectedTire,
                selectedTrack,
                selectedDriver,
                selectedTeam
            );
        }

        EndDrawing();
    }

    // Release texture and audio resources before exiting.
    for (int i = 0; i < 5; i++)
    {
        UnloadTexture(cars[i]);
    }

    for (int i = 0; i < 3; i++)
    {
        UnloadTexture(tracks[i]);
    }

    for (int i = 0; i < 7; i++)
    {
        UnloadTexture(drivers[i]);
    }

    for (int i = 0; i < 4; i++)
    {
        UnloadTexture(teams[i]);
    }

    if (musicReady)
    {
        StopMusicStream(menuMusic);
        UnloadMusicStream(menuMusic);
    }

    CloseGameAudio();
    CloseWindow();

    return 0;
}