#include "Board.h"
#include "Pieces.h"

#include <cctype>

Board::Board() {}

std::unique_ptr<Piece> Board::createPiece(char c)
{
	Color color = std::isupper((unsigned char)c) ? Color::WHITE : Color::BLACK;
	switch (std::tolower((unsigned char)c))
	{
	case 'k': return std::unique_ptr<Piece>(new King(color));
	case 'r': return std::unique_ptr<Piece>(new Rook(color));
	default:  return nullptr; 
	}
}

void Board::loadFromString(const std::string& boardStr)
{
	for (int i = 0; i < 64 && i < (int)boardStr.size(); i++)
	{
		_grid[i / 8][i % 8] = createPiece(boardStr[i]);
	}
}

std::string Board::toString() const
{
	std::string s;
	for (int r = 0; r < 8; r++)
	{
		for (int c = 0; c < 8; c++)
		{
			s += _grid[r][c] ? _grid[r][c]->toChar() : '#';
		}
	}
	return s;
}

const Piece* Board::getPiece(const Position& pos) const
{
	return _grid[pos.row][pos.col].get();
}

bool Board::isPathClear(const Position& from, const Position& to) const
{
	int stepR = (to.row > from.row) - (to.row < from.row);
	int stepC = (to.col > from.col) - (to.col < from.col);
	Position p = { from.row + stepR, from.col + stepC };
	while (p != to)
	{
		if (_grid[p.row][p.col])
		{
			return false;
		}
		p.row += stepR;
		p.col += stepC;
	}
	return true;
}

bool Board::findKing(Color color, Position& out) const
{
	for (int r = 0; r < 8; r++)
	{
		for (int c = 0; c < 8; c++)
		{
			const Piece* p = _grid[r][c].get();
			if (p && p->getColor() == color && std::tolower((unsigned char)p->toChar()) == 'k')
			{
				out = { r, c };
				return true;
			}
		}
	}
	return false;
}

bool Board::isInCheck(Color color) const
{
	Position king;
	if (!findKing(color, king))
	{
		return false;
	}
	for (int r = 0; r < 8; r++)
	{
		for (int c = 0; c < 8; c++)
		{
			const Piece* p = _grid[r][c].get();
			if (p && p->getColor() != color && p->canMove(*this, { r, c }, king))
			{
				return true;
			}
		}
	}
	return false;
}

void Board::movePiece(const Position& from, const Position& to)
{
	_grid[to.row][to.col] = std::move(_grid[from.row][from.col]);
}

bool Board::wouldLeaveInCheck(const Position& from, const Position& to, Color color)
{
	std::unique_ptr<Piece> captured = std::move(_grid[to.row][to.col]);
	_grid[to.row][to.col] = std::move(_grid[from.row][from.col]);

	bool inCheck = isInCheck(color);

	_grid[from.row][from.col] = std::move(_grid[to.row][to.col]);
	_grid[to.row][to.col] = std::move(captured);
	return inCheck;
}

bool Board::hasLegalMove(Color color)
{
	for (int fr = 0; fr < 8; fr++)
		for (int fc = 0; fc < 8; fc++)
		{
			const Piece* p = _grid[fr][fc].get();
			if (!p || p->getColor() != color)
			{
				continue;
			}
			for (int tr = 0; tr < 8; tr++)
				for (int tc = 0; tc < 8; tc++)
				{
					Position from = { fr, fc }, to = { tr, tc };
					if (p->canMove(*this, from, to) && !wouldLeaveInCheck(from, to, color))
					{
						return true;
					}
				}
		}
	return false;
}
