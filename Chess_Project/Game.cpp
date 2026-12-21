#include "Game.h"
#include <cctype>

Game::Game(const std::string& boardStr)
{
	_board.loadFromString(boardStr);
	_turn = (boardStr.size() > 64 && boardStr[64] == '0') ? Color::WHITE : Color::BLACK;
}

std::string Game::getBoardMessage() const
{
	return _board.toString() + (_turn == Color::WHITE ? '0' : '1');
}

bool Game::parseSquare(char letter, char rank, Position& out)
{
	letter = (char)std::tolower((unsigned char)letter);
	if (letter < 'a' || letter > 'h' || rank < '1' || rank > '8')
	{
		return false;
	}
	out.col = letter - 'a';
	out.row = 8 - (rank - '0');
	return true;
}

int Game::processMove(const std::string& move)
{
	Position from, to;
	if (move.size() != 4 || !parseSquare(move[0], move[1], from) || !parseSquare(move[2], move[3], to))
	{
		return INVALID_INDEXES;
	}
	if (from == to)
	{
		return SAME_SQUARE;
	}

	const Piece* piece = _board.getPiece(from);
	if (piece == nullptr || piece->getColor() != _turn)
	{
		return NO_PIECE_AT_SOURCE;
	}

	const Piece* dest = _board.getPiece(to);
	if (dest != nullptr && dest->getColor() == _turn)
	{
		return OWN_PIECE_AT_DEST;
	}

	if (!piece->canMove(_board, from, to))
	{
		return ILLEGAL_PIECE_MOVE;
	}

	if (_board.wouldLeaveInCheck(from, to, _turn))
	{
		return MOVE_CAUSES_SELF_CHECK;
	}

	_board.movePiece(from, to);
	Color opponent = (_turn == Color::WHITE) ? Color::BLACK : Color::WHITE;
	_turn = opponent;

	if (_board.isInCheck(opponent))
	{
		return _board.hasLegalMove(opponent) ? VALID_MOVE_CHECK : VALID_MOVE_CHECKMATE;
	}
	return VALID_MOVE;
}
