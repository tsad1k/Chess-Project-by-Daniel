#include "Pieces.h"
#include "Board.h"
#include <cstdlib>
#include <algorithm>

// ---------- Rook ----------
bool Rook::isValidPattern(const Board& board, const Position& from, const Position& to) const
{
	if (from.row != to.row && from.col != to.col)
	{
		return false;
	}
	return board.isPathClear(from, to);
}

// ---------- King ----------
bool King::isValidPattern(const Board&, const Position& from, const Position& to) const
{
	int dr = std::abs(to.row - from.row);
	int dc = std::abs(to.col - from.col);
	return std::max(dr, dc) == 1;
}