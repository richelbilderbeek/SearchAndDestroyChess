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
    m_captures{},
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
  const chess_piece captured = GetCaptured(move);
  if (!captured.IsNull()) m_captures.push_back(captured);
  m_board.DoMove(move);
  m_whose_turn = (m_whose_turn == piece_color::white ? piece_color::black : piece_color::white);
}

chess_piece chess_game::GetCaptured(const chess_move& move) const
{
  const chess_piece piece = m_board.GetPiece(move.x1, move.y1);
  const chess_piece target = m_board.GetPiece(move.x2, move.y2);
  //En passant: a pawn moves diagonally to an empty square,
  //the captured pawn is next to the square it came from
  if (target.IsNull() && piece.GetType() == pawn && move.x1 != move.x2)
  {
    return m_board.GetPiece(move.x2, move.y1);
  }
  return target;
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

