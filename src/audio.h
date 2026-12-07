#ifndef MONSTER_AUDIO_H
#define MONSTER_AUDIO_H

void InitGameAudio(void);
void UpdateEngineSound(float speed);
void StopEngineSound(void);

void PlayClickSound(void);
void PlayCountdownSound(void);
void PlayStartSound(void);
void PlayCrashSound(void);
void PlayFinishSound(void);
void PlayVictorySound(void);

void CloseGameAudio(void);

#endif