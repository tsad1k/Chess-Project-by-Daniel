#include "Board.h"
#include "Pieces.h"
#include <iostream>

Board::Board()
{
	for (int r = 0; r < 8; ++r)
	{
		for (int c = 0; c < 8; ++c)
		{
			m_board[r][c] = nullptr;
		}
	}
	initStartingPosition();
}

Board::~Board()
{
	clearBoard();
}

void Board::clearBoard()
{
	for (int r = 0; r < 8; ++r)
	{
		for (int c = 0; c < 8; ++c)
		{
			m_board[r][c] = nullptr;
		}
	}
}

void Board::initStartingPosition()
{
/* BLACK */
	m_board[0][0] = new Rook(Color::BLACK);
	m_board[0][1] = new Knight(Color::BLACK);
	m_board[0][2] = new Bishop(Color::BLACK);
	m_board[0][3] = new Queen(Color::BLACK);
	m_board[0][4] = new King(Color::BLACK);
	m_board[0][5] = new Bishop(Color::BLACK);
	m_board[0][6] = new Knight(Color::BLACK);
	m_board[0][7] = new Rook(Color::BLACK);
	for (int c = 0; c < 8; ++c)
	{
		m_board[1][c] = new Pawn(Color::BLACK);
	}

/* WHITE */
	m_board[7][0] = new Rook(Color::WHITE);
	m_board[7][1] = new Knight(Color::WHITE);
	m_board[7][2] = new Bishop(Color::WHITE);
	m_board[7][3] = new Queen(Color::WHITE);
	m_board[7][4] = new King(Color::WHITE);
	m_board[7][5] = new Bishop(Color::WHITE);
	m_board[7][6] = new Knight(Color::WHITE);
	m_board[7][7] = new Rook(Color::WHITE);
	for (int c = 0; c < 8; ++c)
	{
		m_board[6][c] = new Pawn(Color::WHITE);
	}
}

Piece* Board::getPiece(int row, int col) const
{
	if (row < 0 || row >= 8 || col < 0 || col >= 8)
		return nullptr;
	return m_board[row][col];
}

void Board::setPiece(int row, int col, Piece* piece)
{
	if (row < 0 || row >= 8 || col < 0 || col >= 8)
	{
		return;
	}
	m_board[row][col] = piece;
}

bool Board::isPathClear(int fromRow, int fromCol, int toRow, int toCol) const
{
	int stepR = (toRow > fromRow) ? 1 : (toRow < fromRow ? -1 : 0);
	int stepC = (toCol > fromCol) ? 1 : (toCol < fromCol ? -1 : 0);
	int r = fromRow + stepR;
	int c = fromCol + stepC;
	while (r != toRow || c != toCol)
	{
		if (m_board[r][c] != nullptr)
		{
			return false;
		}
		r += stepR;
		c += stepC;
	}
	return true;
}

bool Board::findKing(Color color, int& row, int& col) const
{
	char target = (color == Color::WHITE) ? 'K' : 'k';
	for (int r = 0; r < 8; ++r)
	{
		for (int c = 0; c < 8; ++c)
		{
			if (m_board[r][c] != nullptr && m_board[r][c]->getSymbol() == target)
			{
				row = r;
				col = c;
				return true;
			}
		}
	}
	return false;
}

bool Board::isInCheck(Color color) const
{
	int kingRow = -1;
	int kingCol = -1;
	if (!findKing(color, kingRow, kingCol))
	{
		return false;
	}
	Color enemy = (color == Color::WHITE) ? Color::BLACK : Color::WHITE;
	for (int r = 0; r < 8; ++r)
	{
		for (int c = 0; c < 8; ++c)
		{
			Piece* p = m_board[r][c];
			if (p != nullptr && p->getColor() == enemy)
			{
				if (p->isValidMove(r, c, kingRow, kingCol, *this))
				{
					return true;
				}
			}
		}
	}
	return false;
}

bool Board::hasAnyLegalMove(Color color)
{
	for (int fr = 0; fr < 8; ++fr)
	{
		for (int fc = 0; fc < 8; ++fc)
		{
			Piece* p = m_board[fr][fc];
			if (p == nullptr || p->getColor() != color)
			{
				continue;
			}
			for (int tr = 0; tr < 8; ++tr)
			{
				for (int tc = 0; tc < 8; ++tc)
				{
					if (fr == tr && fc == tc)
					{
						continue;
					}
					Piece* dst = m_board[tr][tc];
					if (dst != nullptr && dst->getColor() == color)
					{
						continue;
					}
					if (!p->isValidMove(fr, fc, tr, tc, *this))
					{
						continue;
					}
					m_board[tr][tc] = p;
					m_board[fr][fc] = nullptr;
					bool stillInCheck = isInCheck(color);
					m_board[fr][fc] = p;
					m_board[tr][tc] = dst;
					if (!stillInCheck)
					{
						return true;
					}
				}
			}
		}
	}
	return false;
}

std::string Board::toProtocolString(Color currentTurn) const
{
	std::string out(65, '#');
	int idx = 0;
	for (int r = 0; r < 8; ++r)
	{
		for (int c = 0; c < 8; ++c)
		{
			out[idx++] = (m_board[r][c] != nullptr) ? m_board[r][c]->getSymbol() : '#';
		}
	}
	out[idx] = (currentTurn == Color::WHITE) ? '0' : '1';
	return out;
}

void Board::printConsole() const
{
	for (int r = 0; r < 8; ++r)
	{
		for (int c = 0; c < 8; ++c)
		{
			std::cout << (m_board[r][c] != nullptr ? m_board[r][c]->getSymbol() : '#') << ' ';
		}
		std::cout << '\n';
	}
}


