#include "Piece.h"
#include "Board.h"
#include <cctype>

char Piece::toChar() const
{
	char c = getSymbol();
	return _color == Color::WHITE ? (char)std::toupper(c) : c;
}

bool Piece::canMove(const Board& board, const Position& from, const Position& to) const
{
	if (from == to)
	{
		return false;
	}
	const Piece* dest = board.getPiece(to);
	if (dest != nullptr && dest->getColor() == _color)
	{
		return false;
	}
	return isValidPattern(board, from, to);
}
