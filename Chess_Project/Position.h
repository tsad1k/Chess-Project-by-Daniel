#pragma once
struct Position
{
	int row;
	int col;

	bool isValid() const
	{ 
		return row >= 0 && row < 8 && col >= 0 && col < 8;
	}
	bool operator==(const Position& o) const
	{ 
		return row == o.row && col == o.col;
	}
	bool operator!=(const Position& o) const
	{ 
		return !(*this == o);
	}
};