#ifndef UnitChessGameH
#define UnitChessGameH

#include <vector>
#include "piece_color.h"
#include "piece_type.h"
#include "chess_board.h"
#include "chess_move.h"
#include "chess_piece.h"

//Manages the correct use of ChessBoard
struct chess_game
{
  chess_game();

  bool CanDoMove(const chess_move& move) const;
  void DoMove(const chess_move& move);



  const chess_board& GetBoard() const { return m_board; }
  ///The captured pieces, in the order in which these were captured
  const std::vector<chess_piece>& GetCaptures() const noexcept { return m_captures; }
  piece_color get_whose_turn() const { return m_whose_turn; }

  const std::vector<std::vector<bool>> GetInSight() const;

  bool IsGameOver() const;
  piece_color GetWinner() const;


  private:
  ///Get the piece that a valid move captures. It is null if there is none
  chess_piece GetCaptured(const chess_move& move) const;

  chess_board m_board;
  std::vector<chess_piece> m_captures;
  piece_color m_whose_turn;

};



#endif
