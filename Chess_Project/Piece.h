#pragma once
#include "Position.h"

class Board;

enum class Color {WHITE, BLACK};

class Piece
{
public:
	Piece(Color color)
	{
		_color = color;
	}
	virtual ~Piece()
	{
	}
	Color getColor() const { return _color; }
	char toChar() const;
	bool canMove(const Board& board, const Position& from, const Position& to) const;

protected:
	virtual char getSymbol() const = 0;
	virtual bool isValidPattern(const Board& board, const Position& from, const Position& to) const = 0;

	Color _color;
};