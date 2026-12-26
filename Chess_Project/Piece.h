#pragma once

class Board;

enum class Color {
    WHITE,
    BLACK
};

class Piece {
protected:
    Color m_color;
    char m_symbol; // 'R','N','B','Q','K','P'

public:
    Piece(Color color, char symbol);
    virtual ~Piece() = default;

    Color getColor() const;
    char getSymbol() const;

    virtual bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const = 0;
};