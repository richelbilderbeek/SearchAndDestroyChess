#include <iostream>
#include "chess_piece.h"

bool operator==(const chess_piece& lhs, const chess_piece& rhs)
{
  return (lhs.GetType() == rhs.GetType()
    && lhs.GetColor() == rhs.GetColor()
    && lhs.IsNull() == rhs.IsNull() );
}

