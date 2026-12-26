#pragma once
#include "Piece.h"

class Rook : public Piece
{
public:
    Rook(Color color);
    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const override;
};

class Bishop : public Piece
{
public:
    Bishop(Color color);
    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const override;
};

class Queen : public Piece
{
public:
    Queen(Color color);
    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const override;
};

class Knight : public Piece
{
public:
    Knight(Color color);
    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const override;
};

class King : public Piece
{
public:
    King(Color color);
    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const override;
};

class Pawn : public Piece
{
public:
    Pawn(Color color);
    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const override;
};
