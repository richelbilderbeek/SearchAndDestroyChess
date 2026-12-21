#include <algorithm>
#include <iostream>
#include <string>
#include <cassert>
#include <chrono>
#include <random>
#include "chess_board.h"
#include "chess_piece.h"

#include "game.h"

chess_game::chess_game()
  : m_board{},
    m_whose_turn(piece_color::white)
{

}

bool chess_game::CanDoMove(const chess_move& move) const
{
  //Regular move
  const chess_piece piece = m_board.GetPiece(move.x1,move.y1);
  //Is it of the right color?
  if (piece.GetColor()!=m_whose_turn) return false;
  //Is the captured piece of the other color?
  //->checked by ChessBoard
  //ChessBoard checks the rest
  return m_board.CanDoMove(move);
}

void chess_game::DoMove(const chess_move& move)
{
  assert(this->CanDoMove(move));
  m_board.DoMove(move);
  m_whose_turn = (m_whose_turn == piece_color::white ? piece_color::black : piece_color::white);
}

bool chess_game::IsGameOver() const
{
  return m_board.IsGameOver();
}

piece_color chess_game::GetWinner() const
{
  assert(this->IsGameOver());
  return m_board.GetWinner();
}

const std::vector<std::vector<bool> > chess_game::GetInSight() const
{
  return m_board.GetInSight(m_whose_turn);
}

