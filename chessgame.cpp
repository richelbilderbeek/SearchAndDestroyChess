#include "chessgame.h"

#include <algorithm>
#include <cassert>
#include <cctype>
#include <cstdlib>
#include <map>
#include <utility>

namespace {

const std::vector<std::string> initial_rows{
  "rnbqkbnr",
  "pppppppp",
  "........",
  "........",
  "........",
  "........",
  "PPPPPPPP",
  "RNBQKBNR"
};

int to_index(const Square& square) noexcept
{
  return (square.y * 8) + square.x;
}

bool is_on_board(const Square& square) noexcept
{
  return std::min(square.x, square.y) >= 0 && std::max(square.x, square.y) < 8;
}

bool has(const std::vector<Square>& squares, const Square& square)
{
  return std::find(squares.begin(), squares.end(), square) != squares.end();
}

/// The direction in which the pawns of a player move
int get_forward(const Color color) noexcept
{
  return color == Color::white ? 1 : -1;
}

/// The row at which the king of a player starts
int get_home_row(const Color color) noexcept
{
  return color == Color::white ? 0 : 7;
}

std::optional<Piece> to_piece(const char c)
{
  if (c == '.') return {};
  const std::map<char, PieceType> types{
    {'k', PieceType::king}, {'q', PieceType::queen}, {'r', PieceType::rook},
    {'b', PieceType::bishop}, {'n', PieceType::knight}, {'p', PieceType::pawn}
  };
  const Color color{std::isupper(c) ? Color::white : Color::black};
  return Piece{color, types.at(static_cast<char>(std::tolower(c)))};
}

} // namespace

bool operator==(const Piece& lhs, const Piece& rhs) noexcept
{
  return std::pair(lhs.color, lhs.type) == std::pair(rhs.color, rhs.type);
}

bool operator==(const Square& lhs, const Square& rhs) noexcept
{
  return to_index(lhs) == to_index(rhs);
}

std::vector<Square> get_all_squares()
{
  std::vector<Square> squares;
  for (int y = 0; y != 8; ++y)
  {
    for (int x = 0; x != 8; ++x) squares.push_back({x, y});
  }
  return squares;
}

ChessGame::ChessGame()
  : ChessGame(initial_rows, Color::white)
{
}

ChessGame::ChessGame(const std::vector<std::string>& rows, const Color player)
  : m_pieces(64),
    m_player{player},
    m_state{State::playing},
    m_was_used(64)
{
  for (const Square& square: get_all_squares())
  {
    const char c{rows[7 - square.y][square.x]};
    set_piece(square, to_piece(c));
    m_was_used[to_index(square)] = c != initial_rows[7 - square.y][square.x];
  }
}

bool ChessGame::can_do_a_move() const
{
  const std::vector<Square> squares{get_all_squares()};
  return std::any_of(squares.begin(), squares.end(), [this](const Square& square)
    {
      if (!is_own_piece(square)) return false;
      const std::vector<Square> moves{get_moves(square)};
      return !moves.empty();
    }
  );
}

bool ChessGame::can_move(const Square& from, const Square& to) const
{
  if (m_state != State::playing || !is_own_piece(from)) return false;
  const std::vector<Square> moves{get_moves(from)};
  return has(moves, to);
}

void ChessGame::do_move(const Square& from, const Square& to)
{
  assert(can_move(from, to));
  Piece piece{*get_piece(from)};
  Square captured{to};
  std::optional<Square> passed;
  if (piece.type == PieceType::pawn)
  {
    if (m_en_passant == to) captured.y = from.y;
    if (std::abs(to.y - from.y) == 2) passed = Square{from.x, (from.y + to.y) / 2};
    if (to.y == get_home_row(Color::white) || to.y == get_home_row(Color::black)) piece.type = PieceType::queen;
  }
  if (piece.type == PieceType::king && std::abs(to.x - from.x) == 2)
  {
    // Castling: the rook moves to the other side of the king
    const Square rook_from{to.x > from.x ? 7 : 0, from.y};
    set_piece({(from.x + to.x) / 2, from.y}, get_piece(rook_from));
    set_piece(rook_from, {});
  }
  const std::optional<Piece> victim{get_piece(captured)};
  set_piece(captured, {});
  set_piece(from, {});
  set_piece(to, piece);
  m_en_passant = passed;
  m_was_used[to_index(from)] = true;
  m_was_used[to_index(to)] = true;
  if (victim)
  {
    m_captures.push_back(*victim);
    if (victim->type == PieceType::king)
    {
      m_state = m_player == Color::white ? State::white_has_won : State::black_has_won;
      return;
    }
  }
  m_player = m_player == Color::white ? Color::black : Color::white;
  if (!can_do_a_move()) m_state = State::draw;
}

std::vector<Square> ChessGame::get_castlings(const Square& from) const
{
  if (m_was_used[to_index(from)]) return {};
  std::vector<Square> squares;
  for (const int direction: {-1, 1})
  {
    const Square rook{direction < 0 ? 0 : 7, from.y};
    if (m_was_used[to_index(rook)]) continue;
    int x{from.x + direction};
    while (is_empty({x, from.y})) x += direction;
    if (x == rook.x) squares.push_back({from.x + (2 * direction), from.y});
  }
  return squares;
}

std::vector<Square> ChessGame::get_moves(const Square& from) const
{
  const PieceType type{get_piece(from)->type};
  if (type == PieceType::pawn) return get_pawn_moves(from);
  std::vector<Square> squares{get_steps(from)};
  if (type == PieceType::king)
  {
    const std::vector<Square> castlings{get_castlings(from)};
    squares.insert(squares.end(), castlings.begin(), castlings.end());
  }
  return squares;
}

std::vector<Square> ChessGame::get_pawn_moves(const Square& from) const
{
  const Color color{get_piece(from)->color};
  const int forward{get_forward(color)};
  std::vector<Square> squares;
  const Square one{from.x, from.y + forward};
  const Square two{from.x, one.y + forward};
  if (is_empty(one))
  {
    squares.push_back(one);
    if (from.y == get_home_row(color) + forward && is_empty(two)) squares.push_back(two);
  }
  for (const int x: {from.x - 1, from.x + 1})
  {
    const Square side{x, one.y};
    if (!is_on_board(side)) continue;
    const std::optional<Piece>& other{get_piece(side)};
    const bool is_enemy{other && other->color != color};
    if (is_enemy || m_en_passant == side) squares.push_back(side);
  }
  return squares;
}

const std::optional<Piece>& ChessGame::get_piece(const Square& square) const
{
  assert(is_on_board(square));
  return m_pieces[to_index(square)];
}

std::vector<Square> ChessGame::get_seen_squares(const Square& from) const
{
  const Piece piece{*get_piece(from)};
  if (piece.type != PieceType::pawn) return {};
  const int forward{get_forward(piece.color)};
  const Square one{from.x, from.y + forward};
  std::vector<Square> squares{one, {from.x - 1, one.y}, {from.x + 1, one.y}};
  if (from.y == get_home_row(piece.color) + forward && is_empty(one)) squares.push_back({from.x, one.y + forward});
  // The pawn that can be captured en passant
  for (const int x: {from.x - 1, from.x + 1})
  {
    if (m_en_passant == Square{x, one.y}) squares.push_back({x, from.y});
  }
  return squares;
}

std::vector<Square> ChessGame::get_steps(const Square& from) const
{
  const std::vector<Square> straight{{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
  const std::vector<Square> diagonal{{1, 1}, {-1, 1}, {1, -1}, {-1, -1}};
  const std::vector<Square> jumps{{1, 2}, {2, 1}, {-1, 2}, {-2, 1}, {1, -2}, {2, -1}, {-1, -2}, {-2, -1}};
  const Piece piece{*get_piece(from)};
  std::vector<Square> directions;
  if (piece.type == PieceType::knight) directions = jumps;
  if (piece.type != PieceType::knight && piece.type != PieceType::bishop) directions = straight;
  if (piece.type != PieceType::knight && piece.type != PieceType::rook)
  {
    directions.insert(directions.end(), diagonal.begin(), diagonal.end());
  }
  const bool is_slider{piece.type != PieceType::knight && piece.type != PieceType::king};
  std::vector<Square> squares;
  for (const Square& direction: directions)
  {
    Square to{from.x + direction.x, from.y + direction.y};
    while (is_empty(to) && is_slider)
    {
      squares.push_back(to);
      to = Square{to.x + direction.x, to.y + direction.y};
    }
    if (!is_on_board(to)) continue;
    const std::optional<Piece>& other{get_piece(to)};
    if (!other || other->color != piece.color) squares.push_back(to);
  }
  return squares;
}

bool ChessGame::is_empty(const Square& square) const
{
  return is_on_board(square) && !get_piece(square);
}

bool ChessGame::is_in_sight(const Square& square) const
{
  if (is_own_piece(square)) return true;
  const std::vector<Square> squares{get_all_squares()};
  return std::any_of(squares.begin(), squares.end(), [&](const Square& from)
    {
      if (!is_own_piece(from)) return false;
      const std::vector<Square> moves{get_moves(from)};
      const std::vector<Square> seen{get_seen_squares(from)};
      return has(moves, square) || has(seen, square);
    }
  );
}

bool ChessGame::is_own_piece(const Square& square) const
{
  const std::optional<Piece>& piece{get_piece(square)};
  return piece && piece->color == m_player;
}

void ChessGame::set_piece(const Square& square, const std::optional<Piece>& piece)
{
  m_pieces[to_index(square)] = piece;
}
