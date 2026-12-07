#include "raylib.h"
#include "audio.h"

// Store audio resources and playback state.
static Music engineMusic;

static Sound clickSound;
static Sound countdownSound;
static Sound startSound;
static Sound crashSound;
static Sound finishSound;
static Sound victorySound;

static bool audioReady = false;
static bool engineReady = false;
static bool enginePlaying = false;

// Initialize the audio device and load sound files.
void InitGameAudio(void)
{
    InitAudioDevice();

    if (!IsAudioDeviceReady())
    {
        return;
    }

    engineMusic = LoadMusicStream("resources/engine.mp3");

    engineReady = IsMusicValid(engineMusic);

    if (engineReady)
    {
        engineMusic.looping = true;

        SetMusicVolume(engineMusic, 0.15f);
        SetMusicPitch(engineMusic, 0.8f);
    }

    // Load sound effects.
    clickSound = LoadSound("resources/click.mp3");
    countdownSound = LoadSound("resources/countdown.mp3");
    startSound = LoadSound("resources/start.mp3");
    crashSound = LoadSound("resources/crash.mp3");
    finishSound = LoadSound("resources/finish.mp3");
    victorySound = LoadSound("resources/victory.mp3");

    // Adjust individual sound effect volumes.
    SetSoundVolume(clickSound, 0.3f);
    SetSoundVolume(countdownSound, 0.5f);
    SetSoundVolume(startSound, 0.5f);
    SetSoundVolume(crashSound, 0.7f);
    SetSoundVolume(finishSound, 0.5f);
    SetSoundVolume(victorySound, 0.6f);

    audioReady = true;
}

// Adjust engine pitch and volume according to speed.
void UpdateEngineSound(float speed)
{
    if (!audioReady || !engineReady)
    {
        return;
    }

    float pitch = 0.8f + speed / 1000.0f;
    float volume = 0.08f + speed / 5000.0f;

    SetMusicPitch(engineMusic, pitch);
    SetMusicVolume(engineMusic, volume);

    if (!enginePlaying)
    {
        PlayMusicStream(engineMusic);
        enginePlaying = true;
    }

    UpdateMusicStream(engineMusic);
}

// Stop engine playback.
void StopEngineSound(void)
{
    if (audioReady && engineReady && enginePlaying)
    {
        StopMusicStream(engineMusic);
        enginePlaying = false;
    }
}

// Play sound effects when audio is available.
void PlayClickSound(void)
{
    if (audioReady)
    {
        PlaySound(clickSound);
    }
}

void PlayCountdownSound(void)
{
    if (audioReady)
    {
        PlaySound(countdownSound);
    }
}

void PlayStartSound(void)
{
    if (audioReady)
    {
        PlaySound(startSound);
    }
}

void PlayCrashSound(void)
{
    if (audioReady)
    {
        PlaySound(crashSound);
    }
}

void PlayFinishSound(void)
{
    if (audioReady)
    {
        PlaySound(finishSound);
    }
}

void PlayVictorySound(void)
{
    if (audioReady)
    {
        PlaySound(victorySound);
    }
}

// Release audio resources before closing the game.
void CloseGameAudio(void)
{
    if (!audioReady)
    {
        return;
    }

    if (engineReady)
    {
        StopEngineSound();
        UnloadMusicStream(engineMusic);
    }

    UnloadSound(clickSound);
    UnloadSound(countdownSound);
    UnloadSound(startSound);
    UnloadSound(crashSound);
    UnloadSound(finishSound);
    UnloadSound(victorySound);

    CloseAudioDevice();

    audioReady = false;
    engineReady = false;
}