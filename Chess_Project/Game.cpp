#include "Game.h"
#include "Piece.h"

Game::Game() : m_turn(Color::WHITE), m_gameOver(false)
{
}

std::string Game::getInitString() const
{
    return m_board.toProtocolString(m_turn);
}

bool Game::parseMove(const std::string& moveStr, int& fromRow, int& fromCol, int& toRow, int& toCol) const
{
    if (moveStr.size() < 4)
    {
        return false;
    }
    char fCol = moveStr[0];
    char fRow = moveStr[1];
    char tCol = moveStr[2];
    char tRow = moveStr[3];
    if (fCol < 'a' || fCol > 'h' || tCol < 'a' || tCol > 'h')
    {
        return false;
    }
    if (fRow < '1' || fRow > '8' || tRow < '1' || tRow > '8')
    {
        return false;
    }
    fromCol = fCol - 'a';
    toCol = tCol - 'a';
    fromRow = '8' - fRow;
    toRow = '8' - tRow;
    return true;
}

char Game::processMove(const std::string& moveStr)
{
    if (m_gameOver)
    {
        return '8';
    }
    int fr = 0, fc = 0, tr = 0, tc = 0;
    if (!parseMove(moveStr, fr, fc, tr, tc))
    {
        return '6';
    }
    Piece* piece = m_board.getPiece(fr, fc);
    if (piece == nullptr)
    {
        return '2';
    }
    if (piece->getColor() != m_turn)
    {
        return '3';
    }
    if (fr == tr && fc == tc)
    {
        return '6';
    }
    Piece* target = m_board.getPiece(tr, tc);
    if (target != nullptr && target->getColor() == m_turn)
    {
        return '4';
    }

    if (!piece->isValidMove(fr, fc, tr, tc, m_board))
    {
        return '5';
    }
    m_board.setPiece(tr, tc, piece);
    m_board.setPiece(fr, fc, nullptr);
    if (m_board.isInCheck(m_turn))
    {
        m_board.setPiece(fr, fc, piece);
        m_board.setPiece(tr, tc, target);
        return '7';
    }
    delete target;
    Color nextTurn = (m_turn == Color::WHITE) ? Color::BLACK : Color::WHITE;
    bool enemyInCheck = m_board.isInCheck(nextTurn);
    bool enemyHasMove = m_board.hasAnyLegalMove(nextTurn);
    m_turn = nextTurn;
    if (!enemyHasMove && enemyInCheck)
    {
        m_gameOver = true;
        return '8';
    }
    if (enemyInCheck){
        return '1';
    }
    return '0';
}

bool Game::isGameOver() const
{
    return m_gameOver;
}
