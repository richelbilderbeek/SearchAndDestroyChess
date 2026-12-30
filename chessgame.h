#ifndef CHESSGAME_H
#define CHESSGAME_H

#include <optional>
#include <string>
#include <vector>

enum class Color { white, black };

enum class PieceType { king, queen, rook, bishop, knight, pawn };

/// The state of the game
enum class State { playing, white_has_won, black_has_won, draw };

struct Piece
{
  Color color;
  PieceType type;
};

bool operator==(const Piece& lhs, const Piece& rhs) noexcept;

/// A square on the board: a1 is at (0, 0), h8 is at (7, 7)
struct Square
{
  int x;
  int y;
};

bool operator==(const Square& lhs, const Square& rhs) noexcept;

/// All 64 squares of the board
std::vector<Square> get_all_squares();

/// The rules of chess with a fog of war: a player only knows
/// what is at the squares that his/her pieces can see.
class ChessGame
{
public:
  /// Start a game with the pieces at their usual places
  ChessGame();

  /// Start at a position, of which the rows go from rank 8 to rank 1.
  /// A dot is an empty square, white has capitals: KQRBNP.
  /// A king or rook that is at its usual place has not moved yet
  ChessGame(const std::vector<std::string>& rows, const Color player);

  /// Can the current player move his/her piece like this?
  bool can_move(const Square& from, const Square& to) const;

  void do_move(const Square& from, const Square& to);

  /// The pieces that have been captured, first one first
  const std::vector<Piece>& get_captures() const noexcept { return m_captures; }

  /// The player whose turn it is
  Color get_current_player() const noexcept { return m_player; }

  /// The squares where the piece at this square can move to
  std::vector<Square> get_moves(const Square& from) const;

  const std::optional<Piece>& get_piece(const Square& square) const;

  State get_state() const noexcept { return m_state; }

  /// Can the current player see what is at this square?
  bool is_in_sight(const Square& square) const;

  /// Does the current player have a piece at this square?
  bool is_own_piece(const Square& square) const;

private:
  std::vector<Piece> m_captures;

  /// The square that was passed by the pawn that has just moved two squares
  std::optional<Square> m_en_passant;

  std::vector<std::optional<Piece>> m_pieces;
  Color m_player;
  State m_state;

  /// Has there been a move from or to this square?
  std::vector<bool> m_was_used;

  bool can_do_a_move() const;
  std::vector<Square> get_castlings(const Square& from) const;
  std::vector<Square> get_pawn_moves(const Square& from) const;

  /// The squares that are seen by the piece at this square,
  /// yet where it cannot always move to
  std::vector<Square> get_seen_squares(const Square& from) const;

  std::vector<Square> get_steps(const Square& from) const;
  bool is_empty(const Square& square) const;
  void set_piece(const Square& square, const std::optional<Piece>& piece);
};

#endif // CHESSGAME_H
