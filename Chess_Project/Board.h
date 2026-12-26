#pragma once
#include <string>

class Piece;
enum class Color;

class Board {
private:
    Piece* m_board[8][8];

    void clearBoard();
    void initStartingPosition();
    bool findKing(Color color, int& row, int& col) const;

public:
    Board();
    ~Board();

    Piece* getPiece(int row, int col) const;
    void setPiece(int row, int col, Piece* piece);
    bool isPathClear(int fromRow, int fromCol, int toRow, int toCol) const;

    bool isInCheck(Color color) const;
    bool hasAnyLegalMove(Color color);
    std::string toProtocolString(Color currentTurn) const;
    void printConsole() const;
};