#pragma once
#include "raylib.h"

class GameAudio
{
    private:
        Music bgm;
        Sound hitSfx;
        Sound blockSfx;
        Sound lifeLostSfx;
        Sound gameOverSfx;
        bool hasBgm = false;
        bool hasHit = false;
        bool hasBlock = false;
        bool hasLifeLost = false;
        bool hasGameOver = false;

    public:
        GameAudio()
        {
            InitAudioDevice();

            if(FileExists("bgm.mp3"))
            {
                bgm = LoadMusicStream("bgm.mp3");
                bgm.looping = true;
                SetMusicVolume(bgm,0.45f);
                hasBgm = true;
            }
            if(FileExists("hit.wav"))
            {
                hitSfx = LoadSound("hit.wav");
                hasHit = true;
            }
            if(FileExists("block.wav"))
            {
                blockSfx = LoadSound("lose_life.wav");
                hasBlock = true;
            }
            if(FileExists("lose_life.wav"))
            {
                lifeLostSfx = LoadSound("lose_life.wav");
                hasLifeLost = true;
            }
            if(FileExists("gameover.wav"))
            {
                gameOverSfx = LoadSound("gameover.wav");
                hasGameOver = true;
            }
        }

        ~GameAudio()
        {
            if (hasBgm)
            UnloadMusicStream(bgm);

            if(hasHit)
            UnloadSound(hitSfx);

            if(hasBlock)
            UnloadSound(blockSfx);

            if(hasLifeLost)
            UnloadSound(lifeLostSfx);

            if(hasGameOver)
            UnloadSound(gameOverSfx);

            CloseAudioDevice();
        }

        void StartMusic()
        {
            if(hasBgm && !IsMusicStreamPlaying(bgm))
            {
                PlayMusicStream(bgm);
            }
        }

        void StopMusic()
        {
            if(hasBgm && IsMusicStreamPlaying(bgm))
            {
                StopMusicStream(bgm);
            }
        }

        void UpdateMusic()
        {
            if(hasBgm && IsMusicStreamPlaying(bgm))
            {
                UpdateMusicStream(bgm);
            }
        }

        void PlayHit()
        {
            if(hasHit)
            {
                PlaySound(hitSfx);
            }
        }

        void PlayBlockBreak()
        {
            if(hasBlock)
            {
                PlaySound(blockSfx);
            }
            else if(hasHit)
            {
                PlaySound(hitSfx);
            }
        }

        void PlayLifeLost()
        {
            if(hasLifeLost)
            {
                PlaySound(lifeLostSfx);
            }
        }

        void PlayGameOver()
        {
            if(hasGameOver)
            {
                PlaySound(gameOverSfx);
            }
        }
};