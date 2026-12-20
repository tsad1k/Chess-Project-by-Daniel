#pragma once
#include <memory>
#include <string>
#include "Piece.h"

class Board
{
public:
	Board();
	void loadFromString(const std::string& boardStr);
	std::string toString() const;
	const Piece* getPiece(const Position& pos) const;
	bool isPathClear(const Position& from, const Position& to) const;
	bool isInCheck(Color color) const;
	bool wouldLeaveInCheck(const Position& from, const Position& to, Color color);
	bool hasLegalMove(Color color);
	void movePiece(const Position& from, const Position& to);
private:
	std::unique_ptr<Piece> _grid[8][8];
	bool findKing(Color color, Position& out) const;
	static std::unique_ptr<Piece> createPiece(char c);
};