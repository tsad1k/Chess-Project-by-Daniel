#include "Pieces.h"
#include "Board.h"
#include <cmath>

Rook::Rook(Color color) : Piece(color, color == Color::WHITE ? 'R' : 'r')
{
}

bool Rook::isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const
{
	if (fromRow != toRow && fromCol != toCol)
	{
			return false;
	}
	return board.isPathClear(fromRow, fromCol, toRow, toCol);
}

Bishop::Bishop(Color color) : Piece(color, color == Color::WHITE ? 'B' : 'b')
{
}

bool Bishop::isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const
{
	if (std::abs(fromRow - toRow) != std::abs(fromCol - toCol))
	{
		return false;
	}
	return board.isPathClear(fromRow, fromCol, toRow, toCol);
}

Queen::Queen(Color color) : Piece(color, color == Color::WHITE ? 'Q' : 'q')
{
}

bool Queen::isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const
{
	bool straight = (fromRow == toRow || fromCol == toCol);
	bool diag = (std::abs(fromRow - toRow) == std::abs(fromCol - toCol));
	if (!straight && !diag)
	{
		return false;
	}
	return board.isPathClear(fromRow, fromCol, toRow, toCol);
}

Knight::Knight(Color color) : Piece(color, color == Color::WHITE ? 'N' : 'n')
{
}

bool Knight::isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const
{
	int dr = std::abs(fromRow - toRow);
	int dc = std::abs(fromCol - toCol);
	return (dr == 2 && dc == 1) || (dr == 1 && dc == 2);
}

King::King(Color color) : Piece(color, color == Color::WHITE ? 'K' : 'k')
{
}

bool King::isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const
{
	return std::abs(fromRow - toRow) <= 1 && std::abs(fromCol - toCol) <= 1;
}
Pawn::Pawn(Color color) : Piece(color, color == Color::WHITE ? 'P' : 'p')
{
}

bool Pawn::isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const
{
	int dir = (m_color == Color::WHITE) ? -1 : 1;
	int startRow = (m_color == Color::WHITE) ? 6 : 1;
	Piece* target = board.getPiece(toRow, toCol);

	if (fromCol == toCol && toRow == fromRow + dir && target == nullptr)
	{
		return true;
	}
	if (fromCol == toCol && fromRow == startRow && toRow == fromRow + 2 * dir && target == nullptr)
	{
		return board.isPathClear(fromRow, fromCol, toRow, toCol);
	}
	if (std::abs(fromCol - toCol) == 1 && toRow == fromRow + dir && target != nullptr && target->getColor() != m_color)
	{
		return true;
	}
	return false;
}