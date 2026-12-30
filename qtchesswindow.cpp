#include "qtchesswindow.h"

#include <algorithm>

#include <QIcon>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>

namespace {

const QString controls{"Press Enter or click"};

QPixmap get_picture(const QString& name)
{
  return QPixmap(":/images/" + name + ".png");
}

QPixmap get_picture(const Piece& piece)
{
  // In the order of PieceType
  const QString names{"kqrbnp"};
  const QString name{names[static_cast<int>(piece.type)]};
  return get_picture(name + (piece.color == Color::white ? "w" : "b"));
}

void draw(QPainter& painter, const QRectF& rect, const QPixmap& picture)
{
  painter.drawPixmap(rect, picture, picture.rect());
}

/// Draw the outline of a square, at the inside of that square
void draw_outline(QPainter& painter, const QRectF& rect, const QColor& color, const double thickness)
{
  painter.setBrush(Qt::NoBrush);
  painter.setPen(QPen(color, thickness, Qt::SolidLine, Qt::SquareCap, Qt::MiterJoin));
  const double margin{thickness / 2.0};
  painter.drawRect(rect.adjusted(margin, margin, -margin, -margin));
}

/// Draw a text, that is white with a black outline, so that it can be read on anything
void draw_text(QPainter& painter, const QRectF& rect, const QString& text, const double size)
{
  QFont font("sans-serif");
  font.setBold(true);
  font.setPixelSize(std::max(1, static_cast<int>(size)));
  painter.setFont(font);
  painter.setPen(Qt::black);
  for (const QPointF& shift: { QPointF(-1.5, 0.0), QPointF(1.5, 0.0), QPointF(0.0, -1.5), QPointF(0.0, 1.5) })
  {
    painter.drawText(rect.translated(shift), Qt::AlignCenter, text);
  }
  painter.setPen(Qt::white);
  painter.drawText(rect, Qt::AlignCenter, text);
}

} // namespace

QtChessWindow::QtChessWindow(QWidget * parent)
  : QWidget(parent),
    m_page{Page::next_turn},
    m_rng(std::random_device{}()),
    m_shows_captures{false},
    m_shows_coordinates{false}
{
  setWindowTitle("Search And Destroy Chess");
  setWindowIcon(QIcon(":/images/qm.png"));
  setFocusPolicy(Qt::StrongFocus);
  setMinimumSize(160, 160);
  resize(640, 640);
  start();
}

void QtChessWindow::draw_board(QPainter& painter) const
{
  const bool shows_all{m_page == Page::game_over || !has_fog()};
  for (const Square& square: get_all_squares())
  {
    const QRectF rect{get_rect(square)};
    const bool is_dark{(square.x + square.y) % 2 == 0};
    draw(painter, rect, get_picture(is_dark ? "d" : "l"));
    if (!shows_all && !m_game.is_in_sight(square))
    {
      draw(painter, rect, get_picture("qm"));
      continue;
    }
    const std::optional<Piece>& piece{m_game.get_piece(square)};
    if (piece) draw(painter, rect, get_picture(*piece));
  }
}

void QtChessWindow::draw_captures(QPainter& painter) const
{
  const QRectF board{get_board_rect()};
  // Each player can lose 16 pieces
  const double size{board.width() / 16.0};
  const double top{board.center().y() - size};
  painter.fillRect(QRectF(board.left(), top, board.width(), 2.0 * size), QColor(128, 128, 128));
  std::map<Color, int> n_drawn;
  for (const Piece& piece: m_game.get_captures())
  {
    const double x{board.left() + (n_drawn[piece.color] * size)};
    const double y{piece.color == Color::white ? top : top + size};
    draw(painter, QRectF(x, y, size, size), get_picture(piece));
    ++n_drawn[piece.color];
  }
}

void QtChessWindow::draw_coordinates(QPainter& painter) const
{
  const double size{get_board_size() / 32.0};
  const int bottom{is_seen_by_white() ? 0 : 7};
  const int left{is_seen_by_white() ? 0 : 7};
  const auto draw_label = [&](const QPointF& top_left, const char c)
  {
    const QRectF rect(top_left, QSizeF(size, size));
    painter.fillRect(rect, Qt::black);
    draw_text(painter, rect, QString(QChar(c)), 0.8 * size);
  };
  for (int i = 0; i != 8; ++i)
  {
    draw_label(get_rect({i, bottom}).bottomRight() - QPointF(size, size), static_cast<char>('a' + i));
    draw_label(get_rect({left, i}).topLeft(), static_cast<char>('1' + i));
  }
}

void QtChessWindow::draw_cursor_and_moves(QPainter& painter) const
{
  const double thickness{get_board_size() / 160.0};
  if (m_selected)
  {
    for (const Square& square: m_game.get_moves(*m_selected))
    {
      painter.fillRect(get_rect(square), QColor(0, 0, 128, 128));
    }
    draw_outline(painter, get_rect(*m_selected), Qt::blue, 2.0 * thickness);
  }
  draw_outline(painter, get_rect(m_cursor), Qt::red, thickness);
}

QRectF QtChessWindow::get_board_rect() const
{
  const double size{get_board_size()};
  return QRectF((width() - size) / 2.0, (height() - size) / 2.0, size, size);
}

double QtChessWindow::get_board_size() const
{
  return std::min(width(), height());
}

QRectF QtChessWindow::get_rect(const Square& square) const
{
  const QRectF board{get_board_rect()};
  const double size{board.width() / 8.0};
  const int column{is_seen_by_white() ? square.x : 7 - square.x};
  const int row{is_seen_by_white() ? 7 - square.y : square.y};
  return QRectF(board.left() + (column * size), board.top() + (row * size), size, size);
}

QString QtChessWindow::get_text() const
{
  if (m_page == Page::board) return "";
  if (m_page == Page::next_turn)
  {
    const bool is_white{m_game.get_current_player() == Color::white};
    return QString(is_white ? "White" : "Black") + " is next\n\n"
      + (is_white ? "Black" : "White") + ": look away!\n\n"
      + controls + "\nto start your turn";
  }
  const State state{m_game.get_state()};
  QString result{state == State::white_has_won ? "White has won!" : "Black has won!"};
  if (state == State::draw) result = "A draw: no moves left";
  return result + "\n\n" + controls + "\nto play again";
}

QString QtChessWindow::get_version()
{
  return "4.0";
}

void QtChessWindow::go_on()
{
  if (m_page == Page::game_over) start();
  else m_page = Page::board;
}

bool QtChessWindow::has_fog() const
{
  return m_has_fog.at(m_game.get_current_player());
}

bool QtChessWindow::is_seen_by_white() const
{
  return m_game.get_current_player() == Color::white;
}

void QtChessWindow::keyPressEvent(QKeyEvent * event)
{
  // Holding a key does its action once
  if (event->isAutoRepeat()) return;
  const bool is_enter{event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter};
  if (m_page != Page::board)
  {
    if (is_enter) go_on();
    update();
    return;
  }
  switch (event->key())
  {
    case Qt::Key_Up: case Qt::Key_W: move_cursor(0, 1); break;
    case Qt::Key_Right: case Qt::Key_D: move_cursor(1, 0); break;
    case Qt::Key_Down: case Qt::Key_S: move_cursor(0, -1); break;
    case Qt::Key_Left: case Qt::Key_A: move_cursor(-1, 0); break;
    case Qt::Key_Space: case Qt::Key_Q: case Qt::Key_E: select(); break;
    case Qt::Key_C: m_shows_coordinates = !m_shows_coordinates; break;
    case Qt::Key_F: m_has_fog[m_game.get_current_player()] = !has_fog(); break;
    case Qt::Key_P: m_shows_captures = !m_shows_captures; break;
    default: QWidget::keyPressEvent(event);
  }
  update();
}

void QtChessWindow::mouseDoubleClickEvent(QMouseEvent * /* event */)
{
  // Else, a player that clicks twice sees the board of the other player
}

void QtChessWindow::mousePressEvent(QMouseEvent * event)
{
  if (m_page != Page::board)
  {
    go_on();
    update();
    return;
  }
  for (const Square& square: get_all_squares())
  {
    if (!get_rect(square).contains(event->position())) continue;
    m_cursor = square;
    select();
    break;
  }
  update();
}

void QtChessWindow::move_cursor(const int right, const int up)
{
  const int direction{is_seen_by_white() ? 1 : -1};
  m_cursor.x = std::clamp(m_cursor.x + (right * direction), 0, 7);
  m_cursor.y = std::clamp(m_cursor.y + (up * direction), 0, 7);
}

void QtChessWindow::paintEvent(QPaintEvent * /* event */)
{
  QPainter painter(this);
  painter.setRenderHint(QPainter::SmoothPixmapTransform);
  painter.fillRect(rect(), QColor(128, 128, 128));
  const QRectF board{get_board_rect()};
  if (m_page == Page::next_turn)
  {
    painter.setOpacity(0.2);
    for (const Square& square: get_all_squares()) draw(painter, get_rect(square), get_picture("qm"));
    painter.setOpacity(1.0);
    const QRectF top(board.left(), board.top(), board.width(), board.height() / 5.0);
    draw_text(painter, top, "Search And Destroy Chess", board.height() / 16.0);
    const QRectF bottom(board.left(), board.top() + (0.9 * board.height()), board.width(), board.height() / 10.0);
    draw_text(painter, bottom, "Version " + get_version(), board.height() / 32.0);
  }
  else
  {
    draw_board(painter);
  }
  if (m_page == Page::board)
  {
    draw_cursor_and_moves(painter);
    if (m_shows_coordinates) draw_coordinates(painter);
    if (m_shows_captures) draw_captures(painter);
  }
  draw_text(painter, board, get_text(), board.height() / 18.0);
}

void QtChessWindow::select()
{
  if (m_game.is_own_piece(m_cursor))
  {
    m_selected = m_cursor;
    return;
  }
  if (!m_selected) return;
  const Square from{*m_selected};
  m_selected.reset();
  if (!m_game.can_move(from, m_cursor)) return;
  m_game.do_move(from, m_cursor);
  m_page = m_game.get_state() == State::playing ? Page::next_turn : Page::game_over;
  // Put the cursor at a random place, as the next player must not see where it was
  std::uniform_int_distribution<int> distribution(0, 7);
  m_cursor = Square{distribution(m_rng), distribution(m_rng)};
}

void QtChessWindow::start(const ChessGame& game)
{
  m_cursor = Square{3, 3};
  m_game = game;
  m_has_fog = { {Color::white, true}, {Color::black, true} };
  m_page = Page::next_turn;
  m_selected.reset();
  update();
}
