#include "raylib.h"
#include "race.h"
#include "audio.h"
#include <math.h>

// Render a car texture with a rectangle as a fallback.
void DrawRaceCar(Texture2D car, Rectangle destination, Color tint)
{
    if (car.id != 0)
    {
        Rectangle source = {
            0, 0,
            (float)car.width,
            (float)car.height
        };

        DrawTexturePro(
            car, source, destination,
            (Vector2){0, 0}, 0, tint
        );
    }
    else
    {
        DrawRectangleRec(destination, tint);
    }
}

// Calculate the absolute value of a number.
static float AbsoluteValue(float number)
{
    if (number < 0)
    {
        return -number;
    }

    return number;
}

// Calculate the remaining whole seconds of the countdown.
static int CountdownSeconds(float countdown)
{
    int seconds = (int)countdown;

    if (countdown > seconds)
    {
        seconds++;
    }

    return seconds;
}

// Calculate the fraction of the current lap completed.
static float LapProgress(float distance, float lapDistance)
{
    int completedLaps = (int)(distance / lapDistance);

    float currentDistance =
        distance - completedLaps * lapDistance;

    return currentDistance / lapDistance;
}

// Calculate a car's position along the minimap route.
static Vector2 MapPosition(int track, float progress)
{
    const Vector2 routes[3][42] = {
        {
            {500,240}, {1344,240}, {1380,255},
            {1392,288}, {1392,672}, {1380,705},
            {1344,720}, {192,720}, {158,705},
            {144,672}, {144,288}, {158,255},
            {192,240}
        },
        {
            {500,144}, {1344,144}, {1380,158},
            {1392,192}, {1405,222}, {1470,240},
            {1488,288}, {1470,330}, {1405,350},
            {1392,384}, {1392,672}, {1360,720},
            {950,720}, {915,750}, {900,800},
            {860,816}, {760,816}, {725,800},
            {710,750}, {680,720}, {565,720},
            {530,750}, {515,800}, {480,816},
            {380,816}, {345,800}, {330,750},
            {300,720}, {250,710}, {240,670},
            {240,192}, {285,144}
        },
        {
            {500,240}, {670,240}, {720,280},
            {720,575}, {735,615}, {780,625},
            {810,590}, {820,500}, {835,445},
            {885,435}, {920,415}, {930,350},
            {980,335}, {1020,305}, {1020,260},
            {1160,240}, {1200,180}, {1240,144},
            {1440,144}, {1488,180}, {1488,680},
            {1450,720}, {1400,740}, {1380,800},
            {1340,816}, {660,816}, {620,780},
            {590,720}, {260,720}, {230,800},
            {48,816}, {48,190}, {80,145},
            {130,130}, {145,55}, {190,48},
            {300,48}, {335,90}, {345,130},
            {410,145}, {430,210}, {470,240}
        }
    };

    int counts[3] = {13, 32, 42};
    int count = counts[track];

    // Convert lap progress into a segment number.
    float segment = progress * count;

    int current = (int)segment % count;
    int next = (current + 1) % count;

    float t = segment - (int)segment;

    Vector2 a = routes[track][current];
    Vector2 b = routes[track][next];

    Vector2 position;

    position.x = a.x + (b.x - a.x) * t;
    position.y = a.y + (b.y - a.y) * t;

    return position;
}

// Update and render the race using the player's selections.
void DrawRace(
    Texture2D cars[5],
    Texture2D track,
    int selectedCar,
    int selectedTire,
    int selectedTrack,
    int selectedDriver,
    int selectedTeam
)
{
    // Preserve race information between frames.
    static float raceTime = 0;
    static float countdown = 3;
    static float distance = 0;
    static float speed = 0;
    static float carX = 640;

    static bool finished = false;
    static bool crashed = false;
    static bool started = false;
    static bool endSoundPlayed = false;

    static int lastCountdown = -1;
    static int crashReason = 0;
    static int finalPosition = 7;

    // Store previous player positions for the follower car.
    static float path[10002] = {0};
    static int pathCount = 0;

    // Store the distance, speed and lane of each opponent.
    static float opponents[6];
    static float opponentSpeed[6];
    static float opponentMaxSpeed[6];
    static float opponentLane[6];

    static int opponentLaneIndex[6];
    static int opponentCar[6];

    const char *tireNames[3] = {
        "SOFT", "MEDIUM", "HARD"
    };

    const char *driverNames[7] = {
        "KIMI", "CHARLES", "MAX", "GEORGE",
        "LEWIS", "LANDO", "OSCAR"
    };

    const char *teamNames[4] = {
        "FERRARI", "MERCEDES",
        "RED BULL", "MCLAREN"
    };

    // Tire compounds determine acceleration and steering.
    float acceleration[3] = {280, 250, 220};
    float steering[3] = {300, 250, 220};

    Color tireColors[3] = {RED, YELLOW, WHITE};

    // Track settings determine the road's sideways movement.
    float trackCurves[3] = {100, 150, 180};
    float trackTurns[3] = {1900, 1500, 1200};

    float lanes[3] = {-130, 0, 130};

    const int totalLaps = 20;
    const float lapDistance = 5000;
    const float raceDistance = totalLaps * lapDistance;

    const float followerGap = 120;
    const float pathStep = 10;

    // Limit large time steps to maintain stable movement.
    float dt = GetFrameTime();

    if (dt > 0.033f)
    {
        dt = 0.033f;
    }

    // Initialize or restart the race.
    if (!started ||
        ((crashed || finished) && IsKeyPressed(KEY_R)))
    {
        StopEngineSound();

        raceTime = 0;
        countdown = 3;
        distance = 0;
        speed = 0;
        carX = 640;

        crashed = false;
        finished = false;
        started = true;
        endSoundPlayed = false;

        lastCountdown = -1;
        crashReason = 0;
        finalPosition = 7;
        pathCount = 0;

        // Give each opponent a starting position, lane and speed.
        for (int i = 0; i < 6; i++)
        {
            opponents[i] = 180 * (i + 1);

            opponentSpeed[i] = 0;

            opponentMaxSpeed[i] =
                GetRandomValue(470, 650);

            opponentLaneIndex[i] = i % 3;

            opponentLane[i] =
                lanes[opponentLaneIndex[i]];

            opponentCar[i] =
                (selectedCar + 1 + i % 4) % 5;
        }
    }

    // Manage the countdown and starting sounds.
    if (countdown > 0)
    {
        int currentCountdown =
            CountdownSeconds(countdown);

        if (currentCountdown != lastCountdown)
        {
            PlayCountdownSound();
            lastCountdown = currentCountdown;
        }

        countdown -= dt;

        if (countdown <= 0)
        {
            countdown = 0;
            PlayStartSound();
        }
    }

    // Update movement while the race is active.
    if (!finished && !crashed && countdown == 0)
    {
        raceTime += dt;

        if (IsKeyDown(KEY_UP))
        {
            speed += acceleration[selectedTire] * dt;
        }
        else
        {
            speed -= 80 * dt;
        }

        if (IsKeyDown(KEY_DOWN))
        {
            speed -= 300 * dt;
        }

        if (speed < 0)
        {
            speed = 0;
        }

        if (speed > 600)
        {
            speed = 600;
        }

        if (IsKeyDown(KEY_LEFT))
        {
            carX -= steering[selectedTire] * dt;
        }

        if (IsKeyDown(KEY_RIGHT))
        {
            carX += steering[selectedTire] * dt;
        }

        distance += speed * dt;

        if (distance > raceDistance)
        {
            distance = raceDistance;
        }

        // Calculate the current road boundaries.
        float roadCenter = 640 +
            sinf(distance / trackTurns[selectedTrack])
            * trackCurves[selectedTrack];

        float leftEdge = roadCenter - 230;
        float rightEdge = roadCenter + 230;

        float playerLane = carX - roadCenter;

        if (carX - 30 < leftEdge ||
            carX + 30 > rightEdge)
        {
            crashed = true;
            crashReason = 1;
            speed = 0;
        }

        if (!crashed)
        {
            // Record player positions for the follower car.
            while (pathCount < 10002 &&
                   distance >= pathCount * pathStep)
            {
                path[pathCount] = carX;
                pathCount++;
            }

            // Update each computer-controlled opponent.
            for (int i = 0; i < 6; i++)
            {
                if (opponents[i] >= raceDistance)
                {
                    continue;
                }

                float desiredSpeed = opponentMaxSpeed[i];

                bool carAhead = false;

                // Check whether another opponent is directly ahead.
                for (int j = 0; j < 6; j++)
                {
                    if (i == j ||
                        opponents[j] >= raceDistance)
                    {
                        continue;
                    }

                    float gap = opponents[j] - opponents[i];

                    if (gap > 0 && gap < 180 &&
                        AbsoluteValue(opponentLane[j] -
                                      opponentLane[i]) < 65)
                    {
                        carAhead = true;

                        if (opponentSpeed[j] < desiredSpeed)
                        {
                            desiredSpeed = opponentSpeed[j];
                        }
                    }
                }

                // Check whether the player's car is ahead.
                float playerGap = distance - opponents[i];

                if (playerGap > 0 && playerGap < 180 &&
                    AbsoluteValue(playerLane -
                                  opponentLane[i]) < 65)
                {
                    carAhead = true;

                    if (speed < desiredSpeed)
                    {
                        desiredSpeed = speed;
                    }
                }

                // Attempt to overtake using a neighboring lane.
                if (carAhead &&
                    opponentLane[i] ==
                    lanes[opponentLaneIndex[i]])
                {
                    int nextLane;

                    if (opponentLaneIndex[i] == 0)
                    {
                        nextLane = 1;
                    }
                    else if (opponentLaneIndex[i] == 2)
                    {
                        nextLane = 1;
                    }
                    else
                    {
                        nextLane = GetRandomValue(0, 1) * 2;
                    }

                    bool laneClear = true;

                    // Check for nearby opponents in the chosen lane.
                    for (int j = 0; j < 6; j++)
                    {
                        if (i == j ||
                            opponents[j] >= raceDistance)
                        {
                            continue;
                        }

                        if (AbsoluteValue(opponents[j] -
                                          opponents[i]) < 180 &&
                            (AbsoluteValue(opponentLane[j] -
                                           lanes[nextLane]) < 70 ||
                             opponentLaneIndex[j] == nextLane))
                        {
                            laneClear = false;
                        }
                    }

                    // Check whether the player occupies that lane.
                    if (AbsoluteValue(playerGap) < 180 &&
                        AbsoluteValue(playerLane -
                                      lanes[nextLane]) < 70)
                    {
                        laneClear = false;
                    }

                    if (laneClear)
                    {
                        opponentLaneIndex[i] = nextLane;
                    }
                }

                // Accelerate or slow down toward the desired speed.
                if (opponentSpeed[i] < desiredSpeed)
                {
                    opponentSpeed[i] += 220 * dt;

                    if (opponentSpeed[i] > desiredSpeed)
                    {
                        opponentSpeed[i] = desiredSpeed;
                    }
                }
                else if (opponentSpeed[i] > desiredSpeed)
                {
                    opponentSpeed[i] -= 300 * dt;

                    if (opponentSpeed[i] < desiredSpeed)
                    {
                        opponentSpeed[i] = desiredSpeed;
                    }
                }

                // Move toward the selected lane.
                float targetLane =
                    lanes[opponentLaneIndex[i]];

                if (opponentLane[i] < targetLane)
                {
                    opponentLane[i] += 150 * dt;

                    if (opponentLane[i] > targetLane)
                    {
                        opponentLane[i] = targetLane;
                    }
                }
                else if (opponentLane[i] > targetLane)
                {
                    opponentLane[i] -= 150 * dt;

                    if (opponentLane[i] < targetLane)
                    {
                        opponentLane[i] = targetLane;
                    }
                }

                opponents[i] += opponentSpeed[i] * dt;

                if (opponents[i] >= raceDistance)
                {
                    opponents[i] = raceDistance;
                    opponentSpeed[i] = 0;
                }
            }

            // Detect collisions between the player and opponents.
            Rectangle playerBox = {
                carX - 30, 530, 60, 100
            };

            for (int i = 0; i < 6; i++)
            {
                if (opponents[i] >= raceDistance)
                {
                    continue;
                }

                float difference = opponents[i] - distance;

                Rectangle opponentBox = {
                    roadCenter + opponentLane[i] - 25,
                    530 - difference,
                    50,
                    90
                };

                if (CheckCollisionRecs(playerBox, opponentBox))
                {
                    crashed = true;
                    crashReason = 2;
                    speed = 0;
                }
            }

            // Determine final placement when the player finishes.
            if (!crashed && distance >= raceDistance)
            {
                finished = true;
                speed = 0;
                finalPosition = 1;

                for (int i = 0; i < 6; i++)
                {
                    if (opponents[i] >= raceDistance)
                    {
                        finalPosition++;
                    }
                }
            }
        }
    }

    // Update engine audio according to the race state.
    if (!crashed && !finished && countdown == 0)
    {
        UpdateEngineSound(speed);
    }
    else
    {
        StopEngineSound();
    }

    if (crashed && !endSoundPlayed)
    {
        PlayCrashSound();
        endSoundPlayed = true;
    }

    if (finished && !endSoundPlayed)
    {
        if (finalPosition == 1)
        {
            PlayVictorySound();
        }
        else
        {
            PlayFinishSound();
        }

        endSoundPlayed = true;
    }

    // Draw the road and its boundaries.
    ClearBackground((Color){0, 125, 55, 255});

    float roadCenter = 640 +
        sinf(distance / trackTurns[selectedTrack])
        * trackCurves[selectedTrack];

    DrawRectangle(
        (int)roadCenter - 230,
        0, 460, 720, DARKGRAY
    );

    DrawRectangle(
        (int)roadCenter - 230,
        0, 8, 720, WHITE
    );

    DrawRectangle(
        (int)roadCenter + 222,
        0, 8, 720, WHITE
    );

    // Repeat road markings to simulate forward movement.
    for (int i = 0; i < 12; i++)
    {
        int y = i * 90 + (int)distance % 90;

        DrawRectangle(
            (int)roadCenter - 4,
            y, 8, 45, WHITE
        );
    }

    // Draw opponents within the visible distance range.
    for (int i = 0; i < 6; i++)
    {
        if (opponents[i] >= raceDistance)
        {
            continue;
        }

        float difference = opponents[i] - distance;

        if (difference > -200 && difference < 700)
        {
            Rectangle opponentBox = {
                roadCenter + opponentLane[i] - 25,
                530 - difference,
                50,
                90
            };

            DrawRaceCar(
                cars[opponentCar[i]],
                opponentBox,
                WHITE
            );
        }
    }

    // Position the follower using a previous player position.
    float followerDistance = distance - followerGap;

    if (followerDistance >= 0)
    {
        int point = (int)(followerDistance / pathStep);

        if (point >= 0 && point < pathCount)
        {
            float followerX = path[point];

            Rectangle followerBox = {
                followerX - 20, 650, 40, 65
            };

            DrawRaceCar(cars[2], followerBox, PURPLE);
        }
    }

    Rectangle playerBox = {
        carX - 30, 530, 60, 100
    };

    DrawRaceCar(cars[selectedCar], playerBox, WHITE);

    // Calculate the current lap and race position.
    int lap = (int)(distance / lapDistance) + 1;

    if (lap > totalLaps)
    {
        lap = totalLaps;
    }

    int position = 1;

    for (int i = 0; i < 6; i++)
    {
        if (opponents[i] > distance)
        {
            position++;
        }
    }

    if (finished)
    {
        position = finalPosition;
    }

    // Display lap, position and elapsed time.
    DrawRectangle(0, 0, 1280, 75, BLACK);

    DrawText(
        TextFormat("LAP %d / 20", lap),
        40, 20, 30, PINK
    );

    DrawText(
        TextFormat("POSITION P%d / 7", position),
        420, 20, 30, WHITE
    );

    int minutes = (int)raceTime / 60;
    int seconds = (int)raceTime % 60;

    DrawText(
        TextFormat("TIME %02d:%02d", minutes, seconds),
        920, 20, 30, PINK
    );

    // Display the selected driver, team and speed.
    DrawRectangle(20, 100, 190, 190, BLACK);
    DrawRectangleLines(20, 100, 190, 190, PINK);

    DrawText("DRIVER", 35, 115, 18, PINK);

    DrawText(
        driverNames[selectedDriver],
        35, 140, 25, WHITE
    );

    DrawText("TEAM", 35, 180, 18, PINK);

    DrawText(
        teamNames[selectedTeam],
        35, 205, 23, WHITE
    );

    DrawText(
        TextFormat("SPEED: %d", (int)speed),
        35, 255, 20, WHITE
    );

    // Display the selected tire compound.
    DrawRectangle(20, 310, 190, 125, BLACK);
    DrawRectangleLines(20, 310, 190, 125, PINK);

    DrawText("TIRES", 35, 325, 20, PINK);

    DrawRing(
        (Vector2){65, 385},
        19, 28,
        0, 360, 60,
        tireColors[selectedTire]
    );

    DrawText(
        tireNames[selectedTire],
        105, 375, 20, WHITE
    );

    // Draw the minimap and track information.
    DrawRectangle(1030, 100, 230, 220, BLACK);
    DrawRectangleLines(1030, 100, 230, 220, PINK);

    DrawText(
        TextFormat("TRACK %d", selectedTrack + 1),
        1090, 115, 25, PINK
    );

    if (track.id != 0)
    {
        // Choose the smaller scale to preserve the image proportions.
        float widthScale = 200.0f / track.width;
        float heightScale = 150.0f / track.height;

        float scale = widthScale;

        if (heightScale < widthScale)
        {
            scale = heightScale;
        }

        float w = track.width * scale;
        float h = track.height * scale;

        DrawTextureEx(
            track,
            (Vector2){
                1145 - w / 2,
                225 - h / 2
            },
            0, scale, WHITE
        );

        // Display opponent positions on the minimap.
        for (int i = 0; i < 6; i++)
        {
            if (opponents[i] >= raceDistance)
            {
                continue;
            }

            Vector2 opponentDot = MapPosition(
                selectedTrack,
                LapProgress(opponents[i], lapDistance)
            );

            DrawCircle(
                (int)(1145 - w / 2 +
                      opponentDot.x * w / 1536),
                (int)(225 - h / 2 +
                      opponentDot.y * h / 960),
                3,
                WHITE
            );
        }

        // Display the player using a larger pink marker.
        Vector2 dot = MapPosition(
            selectedTrack,
            LapProgress(distance, lapDistance)
        );

        DrawCircle(
            (int)(1145 - w / 2 + dot.x * w / 1536),
            (int)(225 - h / 2 + dot.y * h / 960),
            5,
            PINK
        );
    }

    DrawRectangle(250, 690, 780, 30, BLACK);

    DrawText(
        "UP = GAS   DOWN = BRAKE   LEFT/RIGHT = STEER",
        365, 695, 18, WHITE
    );

    // Display the starting lights and countdown.
    if (countdown > 0 || raceTime < 0.6f)
    {
        DrawRectangle(490, 290, 300, 120, BLACK);

        int remainingSeconds =
            CountdownSeconds(countdown);

        for (int i = 0; i < 3; i++)
        {
            Color light = DARKGRAY;

            if (countdown == 0)
            {
                light = GREEN;
            }
            else if (i < remainingSeconds)
            {
                light = RED;
            }

            DrawCircle(
                550 + i * 90,
                325,
                22,
                light
            );
        }

        const char *message;

        if (countdown > 0)
        {
            message = TextFormat("%d", remainingSeconds);
        }
        else
        {
            message = "GO!";
        }

        DrawText(
            message,
            640 - MeasureText(message, 30) / 2,
            365, 30, WHITE
        );
    }

    // Display the crash message and restart instructions.
    if (crashed)
    {
        DrawRectangle(
            0, 0, 1280, 720,
            Fade(BLACK, 0.6f)
        );

        DrawRectangle(300, 230, 680, 260, BLACK);
        DrawRectangleLines(300, 230, 680, 260, PINK);

        DrawText(
            "YOU CRASHED!",
            440, 270, 45, PINK
        );

        if (crashReason == 1)
        {
            DrawText(
                "You went off the track.",
                450, 340, 25, WHITE
            );
        }
        else if (crashReason == 2)
        {
            DrawText(
                "You collided with another car.",
                405, 340, 25, WHITE
            );
        }

        DrawRectangle(440, 400, 400, 55, PINK);

        DrawText(
            "PRESS R TO RESTART",
            475, 415, 25, BLACK
        );
    }

    // Display the final race results.
    if (finished)
    {
        DrawRectangle(300, 230, 680, 260, BLACK);
        DrawRectangleLines(300, 230, 680, 260, PINK);

        if (position == 1)
        {
            DrawText(
                "YOU WON!",
                515, 270, 45, PINK
            );
        }
        else
        {
            DrawText(
                "RACE FINISHED!",
                450, 270, 40, PINK
            );
        }

        DrawText(
            TextFormat("FINAL POSITION: P%d", position),
            420, 340, 30, WHITE
        );

        DrawText(
            TextFormat("TIME: %02d:%02d", minutes, seconds),
            470, 395, 25, WHITE
        );

        DrawText(
            "PRESS R TO RESTART",
            475, 450, 25, PINK
        );
    }
}