#pragma once
#include "raylib.h"
#include <vector>

struct PixelDot
{
    Vector2 pos;
    Vector2 vel;
    float life;
};
inline void DrawTetrisTile(int x, int y, int size)
{
    int band = size/6;
    DrawRectangle(x,y,size,size,BLACK);
    DrawRectangle(x+band,y+band,size-2*band,size-2*band,WHITE);
    DrawRectangle(x+2*band,y+2*band,size-4*band,size-4*band,BLACK);
}

inline void DrawReflectiveBall(int centerX, int centerY, int radius)   //Draws the ball, Syntax : DrawCircle(Center(x),Center(y),radius,COLOUR)
{
    DrawCircle(centerX, centerY, radius, BLACK);
    DrawCircle(centerX-radius/3,centerY-radius/3,radius/3,WHITE);
}

inline void DrawPixelHeart(int x, int y, int scale)
{
    const char*heart[7] = 
    {
       "01100110",
       "11111111",
       "11111111",
       "11111111",
       "01111110",
       "00111100",
       "00011000",
    };

    for (int r=0;r<7;r++)
    {
        for(int c=0; c<8; c++)
        {
            if(heart[r][c]=='1')
            {
                DrawRectangle(x+c*scale,y+r*scale,scale,scale,BLACK);
            }
        }
    }
}

inline void DrawBottomSpikes (int screenWidth, int screenHeight, int spikeWidth = 16, int spikeHeight = 14)
{
    for(int x = 0; x<screenWidth; x+=spikeWidth)
    {
        Vector2 topTip = {(float)(x+spikeWidth/2),(float)(screenHeight-spikeHeight)};
        Vector2 bottomLeft = {(float)x,(float)screenHeight};
        Vector2 bottomRight = {(float)(x + spikeWidth),(float)screenHeight};
        DrawTriangle(topTip, bottomLeft, bottomRight, BLACK);
    }
}

inline void DrawPixelBurst (const std::vector<PixelDot>& dots)
{
    for(const auto& d : dots)
    {
        if(d.life > 0.0f)
        {
            DrawRectangle((int)d.pos.x, (int)d.pos.y, 4,4,BLACK);
        }
    }
}

