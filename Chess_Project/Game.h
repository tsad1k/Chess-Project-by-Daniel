#pragma once
#include <string>
#include "Board.h"

enum MoveResult
{
	VALID_MOVE = 0,
	VALID_MOVE_CHECK = 1, 
	NO_PIECE_AT_SOURCE = 2,
	OWN_PIECE_AT_DEST = 3,
	MOVE_CAUSES_SELF_CHECK = 4,
	INVALID_INDEXES = 5,
	ILLEGAL_PIECE_MOVE = 6,
	SAME_SQUARE = 7,
	VALID_MOVE_CHECKMATE = 8
};

class Game
{
public:
	explicit Game(const std::string& boardStr);
	std::string getBoardMessage() const;
	int processMove(const std::string& move);

private:
	Board _board;
	Color _turn;
	static bool parseSquare(char file, char rank, Position& out);
};
