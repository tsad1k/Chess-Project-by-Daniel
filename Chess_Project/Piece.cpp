#include "Piece.h"

Piece::Piece(Color color, char symbol) : m_color(color), m_symbol(symbol)
{
}

Color Piece::getColor() const
{
    return m_color;
}

char Piece::getSymbol() const
{
    return m_symbol;
}