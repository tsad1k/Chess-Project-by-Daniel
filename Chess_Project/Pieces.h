#pragma once
#include "Piece.h"

class King : public Piece
{
public:
	explicit King(Color c) : Piece(c) {}
protected:
	char getSymbol() const override { return 'k'; }
	bool isValidPattern(const Board& board, const Position& from, const Position& to) const override;
};

class Rook : public Piece
{
public:
	explicit Rook(Color c) : Piece(c) {}
protected:
	char getSymbol() const override { return 'r'; }
	bool isValidPattern(const Board& board, const Position& from, const Position& to) const override;
};