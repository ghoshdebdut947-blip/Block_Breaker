#pragma once
#include "raylib.h"
#include "sprite.h"
#include "highscore.h"
#include "audio.h"
#include <vector>
#include <cmath>

enum GameScreen 
{
    SCREEN_START,
    SCREEN_PLAY,
    SCREEN_GAMEOVER
};

struct Tile
{
    Rectangle rect;
    bool active;
};

class BrickBreakerGame
{
    private:
        const int screenWidth = 640;
        const int screenHeight = 720;
        const int cols = 15;
        const int cell = (screenWidth - 20)/cols;
        const int tileSize = 41-3;
        const float topWall = 52.0f;
        const float spikeHeight = 14.0f;
        const float ballRadius = 8.0f;

        GameScreen currentScreen = SCREEN_START;
        int highScore = 0;
        GameAudio audio;

        std::vector<Tile> tiles;
        std::vector<PixelDot> burstDots;
        Rectangle paddle;
        Vector2 ballPos;
        Vector2 ballVel;
        bool ballStuck = true;
        bool ballBursting = false;
        float burstTimer = 0.0f;
        int lives = 3;
        int score = 0;
        float speedMultiplier = 1.0f;
        double lastSpeedupTime = 0.0;

        void SpawnPixelBurst(Vector2 origin)
        {
            burstDots.clear();
            for(int i=0;i<28;i++)
            {
                float angle = (float)GetRandomValue(190,350)*DEG2RAD;
                float speed = (float)GetRandomValue(80,260)/60.0f;
                burstDots.push_back({origin, {cosf(angle)*speed, sinf(angle)*speed},1.0f});
            }
        }

        void SpawnRandomRow(float yPos)
        {
            int spawned = 0;
            for(int col=0; col<cols; col++)
            {
                if(GetRandomValue(0,99)<65)
                {
                    tiles.push_back({{(float)(12+col*cell),yPos,(float)tileSize,(float)tileSize},true});
                    spawned++;
                }
            }

            if(spawned<4)
            {
                for(int col=0; col<cols && spawned<4; col +=3)
                {
                    tiles.push_back({{(float)(12+col*cell),yPos,(float)tileSize,(float)tileSize},true});
                    spawned++;
                }
            }
        }

        void Reset()
        {
            tiles.clear();
            burstDots.clear();
            for(int r=0;r<4;r++)
            {
                SpawnRandomRow(topWall+14+r*cell);
            }
            paddle = {screenWidth/2.0f-55,screenHeight-52.0f,110,14};
            ballStuck = true;
            ballBursting = false;
            burstTimer = 0.0f;
            lives = 3;
            score = 0;
            speedMultiplier = 1.0f;
            lastSpeedupTime = GetTime();
            audio.StartMusic();
        }

        public:
            BrickBreakerGame()
            {
                highScore = LoadHighScore();
                Reset();
            }

            void Update(float moveAxis, bool actionPressed)
            {
                audio.UpdateMusic();

                if(currentScreen == SCREEN_START)
                {
                    if(actionPressed)
                    {
                        Reset();
                        currentScreen = SCREEN_PLAY;
                    }
                    return;
                }

                if(currentScreen == SCREEN_GAMEOVER)
                {
                    for(auto& d: burstDots)
                    {
                        if(d.life>0.0f)
                        {
                            d.pos.x += d.vel.x;
                            d.pos.y += d.vel.y;
                            d.vel.y += 0.12f;
                            d.life -= 0.025f;
                        }
                    }

                    if(actionPressed)
                    {
                        Reset();
                        currentScreen = SCREEN_PLAY;
                    }
                    return;
                }

                paddle.x += moveAxis*9.0f;
                if(paddle.x<12)
                {
                    paddle.x = 12;
                }
                if(paddle.x>screenWidth-12-paddle.width)
                {
                    paddle.x = screenWidth-12-paddle.width;
                }

                if(ballBursting)
                {
                    for(auto& d:burstDots)
                    {
                        if(d.life > 0.0f)
                        {
                            d.pos.x += d.vel.x;
                            d.pos.y += d.vel.y;
                            d.vel.y += 0.12f;
                            d.life -= 0.025f;
                        }
                    }

                    burstTimer -= GetFrameTime();
                    if(burstTimer <= 0.0f)
                    {
                        ballBursting = false;
                        burstDots.clear();
                        lives--;
                        if(lives <= 0)
                        {
                            audio.StopMusic();
                            audio.PlayGameOver();
                            currentScreen = SCREEN_GAMEOVER;
                        }
                        else
                        {
                           ballStuck = true;
                        }
                    }
                    return;
                }

                if(!ballStuck && (GetTime()-lastSpeedupTime>=50.0))
                {
                    speedMultiplier+=0.15f;
                    ballVel.x *= 1.15f;
                    ballVel.y *= 1.15f;
                    lastSpeedupTime=GetTime();
                }

                if(ballStuck)
                {
                    ballPos={paddle.x+paddle.width/2.0f,paddle.y-ballRadius};
                    lastSpeedupTime=GetTime();
                    if(actionPressed)
                    {
                        ballStuck=false;
                        float dirX = (GetRandomValue(0,1)==0)?-4.5f:4.5f;
                        ballVel = {dirX*speedMultiplier,-6.5f*speedMultiplier};
                    }
                    return;
                }
                ballPos.x += ballVel.x;
                ballPos.y += ballVel.y;

                if(ballPos.x-ballRadius<=0)
                {
                    ballPos.x = ballRadius;
                    ballVel.x *= -1;
                    audio.PlayHit();
                }

                else if(ballPos.x+ballRadius >= screenWidth)
                {
                    ballPos.x = screenWidth-ballRadius;
                    ballVel.x *= -1;
                    audio.PlayHit();
                }

                if(ballPos.y-ballRadius<=topWall)
                {
                    ballPos.y = topWall+ballRadius;
                    ballVel.y *= -1;
                    audio.PlayHit();
                }

                if(CheckCollisionCircleRec(ballPos,ballRadius,paddle)&&ballVel.y>0)
                {
                    ballPos.y = paddle.y-ballRadius;
                    float hitOffset = (ballPos.x-(paddle.x+paddle.width/2.0f))/(paddle.width/2.0f);
                    ballVel.x = hitOffset*7.5f*speedMultiplier;
                    ballVel.y = -fabsf(ballVel.y);
                    audio.PlayHit();
                }

                for(auto& t:tiles)
                {
                    if(t.active && CheckCollisionCircleRec(ballPos,ballRadius,t.rect))
                    {
                        t.active = false;
                        score += 10;
                        audio.PlayBlockBreak();

                        if(score>highScore)
                        {
                            highScore=score;
                            SaveHighScore(highScore);
                        }

                        float overlapLeft = (ballPos.x + ballRadius)-t.rect.x;
                        float overlapRight = (t.rect.x + t.rect.width)-(ballPos.x-ballRadius);
                        float overlapTop = (ballPos.y+ballRadius)-t.rect.y;
                        float overlapBottom = (t.rect.y+t.rect.height)-(ballPos.y-ballRadius);
                        float minX = (overlapLeft<overlapRight)?overlapLeft:overlapRight;
                        float minY = (overlapTop<overlapBottom)?overlapTop:overlapBottom;

                        if(minX<minY)
                        {
                            ballVel.x *= -1;
                        }
                        else
                        {
                            ballVel.y *= -1;
                        }
                        break;
                    }
                }
                int activeCount = 0;
                for(const auto&t : tiles)
                {
                    if(t.active)
                    {
                        activeCount++;
                    }
                }

                if(activeCount<=8)
                {
                    for(auto& t:tiles)
                    {
                        if(t.active)
                        {
                            t.rect.y += cell;
                        }
                    }
                    SpawnRandomRow(topWall+14);
                }

                for(const auto& t:tiles)
                {
                    if(t.active && (t.rect.y + t.rect.height>=paddle.y))
                    {
                        audio.StartMusic();
                        audio.PlayGameOver();
                        currentScreen = SCREEN_GAMEOVER;
                    }
                }

                if(ballPos.y+ballRadius>=screenHeight-spikeHeight)
                {
                    ballPos.y=screenHeight-spikeHeight-ballRadius;
                    ballBursting=true;
                    burstTimer=0.65f;
                    SpawnPixelBurst(ballPos);
                    audio.PlayLifeLost();
                }
            }

            void Draw()
            {
                BeginDrawing();
                ClearBackground(WHITE);

                if(currentScreen==SCREEN_START)
                {
                    DrawRectangleLinesEx({16,16,(float)screenWidth-32,(float)screenHeight-32},4,BLACK);

                    const char*title = "BRICK BREAKER";
                    DrawText(title,screenWidth/2-MeasureText(title,52)/2,screenHeight/2-90,52,BLACK);

                    const char*hsText = TextFormat("HIGH SCORE : %05d", highScore);
                    DrawText(hsText,screenWidth/2-MeasureText(hsText,24)/2,screenHeight/2-15,24,BLACK);

                    if(((int)(GetTime()*2)%2)==0)
                    {
                        const char*prompt = "[ PRESS SPACE OR CLICK TO START ]";
                        DrawText(prompt,screenWidth/2-MeasureText(prompt,18)/2,screenHeight/2+75,18,BLACK);
                    }
                    EndDrawing();
                    return;
                }

                for(int i=0; i<lives; i++)
                {
                    DrawPixelHeart(18+i*30,14,3);
                }
                const char*scoreStr = TextFormat("SCORE:%05d",score);
                DrawText(scoreStr,screenWidth/2-MeasureText(scoreStr,26)/2-18,13,26,BLACK);
                DrawLineEx({0,topWall},{(float)screenWidth,topWall},2,BLACK);
                DrawBottomSpikes(screenWidth,screenHeight,16,(int)spikeHeight);
                
                for(const auto&t : tiles)
                {
                    if(t.active)
                    {
                        DrawTetrisTile((int)t.rect.x,(int)t.rect.y,(int)t.rect.width);
                    }
                }

                DrawRectangleRec(paddle,BLACK);

                if(ballBursting)
                {
                    DrawPixelBurst(burstDots);
                }
                else if(currentScreen==SCREEN_PLAY)
                {
                   DrawReflectiveBall((int)ballPos.x,(int)ballPos.y,(int)ballRadius);
                }

                if(currentScreen==SCREEN_GAMEOVER)
                {
                    DrawPixelBurst(burstDots);
                    DrawRectangle(0,0,screenWidth,screenHeight,Fade(WHITE,0.72f));
                    Rectangle box = 
                    {
                        screenWidth/2.0f-230,
                        screenHeight/2.0f-120,
                        460,
                        240
                    };
                    DrawRectangleRec(box,WHITE);
                    DrawRectangleLinesEx(box,4,BLACK);
                    DrawText("GAME OVER", screenWidth/2-MeasureText("GAME OVER",48)/2,(int)box.y+32,48,BLACK);
                    const char*finalStr = TextFormat("FINAL SCORE: %05d",score);
                    DrawText(finalStr,screenWidth/2-MeasureText(finalStr,24)/2,(int)box.y+105,24,BLACK);

                    if(((int)(GetTime()*2)%2)==0)
                    {
                        const char*retryStr = "[ PRESS SPACE OR CLICK TO RETRY ]";
                        DrawText(retryStr,screenWidth/2-MeasureText(retryStr,18)/2,(int)box.y+170,18,BLACK);
                    }
                }

                EndDrawing();
            }
};