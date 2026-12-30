#ifndef QTCHESSWINDOW_H
#define QTCHESSWINDOW_H

#include <map>
#include <optional>
#include <random>

#include <QPixmap>
#include <QWidget>

#include "chessgame.h"

/// What is shown in the window
enum class Page
{
  /// The board is hidden, until the next player starts his/her turn
  next_turn,

  /// The current player does a move
  board,

  /// The game has ended
  game_over
};

/// The window of the game
class QtChessWindow : public QWidget
{
  Q_OBJECT

public:
  explicit QtChessWindow(QWidget * parent = nullptr);

  const Square& get_cursor() const noexcept { return m_cursor; }
  const ChessGame& get_game() const noexcept { return m_game; }
  Page get_page() const noexcept { return m_page; }

  /// Where a square is in the window. The player whose turn it is has his/her pieces at the bottom
  QRectF get_rect(const Square& square) const;

  const std::optional<Square>& get_selected() const noexcept { return m_selected; }

  /// The text that is shown over the board
  QString get_text() const;

  static QString get_version();

  /// Is there a fog for the player whose turn it is?
  bool has_fog() const;

  /// Start a game. The first player must still start his/her turn
  void start(const ChessGame& game = ChessGame());

protected:
  void keyPressEvent(QKeyEvent * event) override;
  void mouseDoubleClickEvent(QMouseEvent * event) override;
  void mousePressEvent(QMouseEvent * event) override;
  void paintEvent(QPaintEvent * event) override;

private:
  Square m_cursor;
  ChessGame m_game;
  std::map<Color, bool> m_has_fog;
  Page m_page;
  std::mt19937 m_rng;
  std::optional<Square> m_selected;
  bool m_shows_captures;
  bool m_shows_coordinates;

  void draw_board(QPainter& painter) const;
  void draw_captures(QPainter& painter) const;
  void draw_coordinates(QPainter& painter) const;
  void draw_cursor_and_moves(QPainter& painter) const;

  /// Go to the next page, if the player must do so
  void go_on();

  /// The size of the board, in pixels
  double get_board_size() const;

  /// The part of the window in which the board is
  QRectF get_board_rect() const;

  /// Is the board seen from the side of white?
  bool is_seen_by_white() const;

  /// Move the cursor, as seen by the current player
  void move_cursor(const int right, const int up);

  /// Select a piece or do a move, at the place of the cursor
  void select();
};

#endif // QTCHESSWINDOW_H
