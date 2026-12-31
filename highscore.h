#pragma once
#include <fstream>

inline int LoadHighScore()
{
    std::ifstream file("highscore.txt");
    int hs = 0;
    if(file.is_open())
    {
        file>>hs;
        file.close();
    }
    return hs;
}

inline void SaveHighScore(int hs)
{
    std::ofstream file("highscore.txt");
    if(file.is_open())
    {
        file<<hs;
        file.close();
    }
}