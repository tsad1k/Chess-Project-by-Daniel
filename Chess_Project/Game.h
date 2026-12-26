#pragma once
#include "Board.h"
#include <string>

class Game
{
private:
    Board m_board;
    Color m_turn;
    bool m_gameOver;

    bool parseMove(const std::string& moveStr, int& fromRow, int& fromCol, int& toRow, int& toCol) const;

public:
    Game();
    std::string getInitString() const;
    char processMove(const std::string& moveStr);
    bool isGameOver() const;
};