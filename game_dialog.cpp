#include "game_dialog.h"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <ctime>
#include <cassert>
#include <map>
#include <vector>
#include <stdexcept>

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/CircleShape.hpp>

#include "chess_board.h"
#include "chess_piece.h"
#include "coordinat_getter.h"

namespace {

//A character is drawn as 5x7 dots, with one empty dot around it
constexpr int label_dot_size{2};
constexpr int label_width{7 * label_dot_size};
constexpr int label_height{9 * label_dot_size};

///The dots of the characters 'a' to 'h' and '1' to '8'.
///Each character has 7 rows, the lowest 5 bits of a row are its dots
const std::map<char, std::array<int, 7>>& get_label_dots()
{
  static const std::map<char, std::array<int, 7>> dots
  {
    { 'a', { 0x00, 0x00, 0x0e, 0x01, 0x0f, 0x11, 0x0f } },
    { 'b', { 0x10, 0x10, 0x1e, 0x11, 0x11, 0x11, 0x1e } },
    { 'c', { 0x00, 0x00, 0x0e, 0x11, 0x10, 0x11, 0x0e } },
    { 'd', { 0x01, 0x01, 0x0f, 0x11, 0x11, 0x11, 0x0f } },
    { 'e', { 0x00, 0x00, 0x0e, 0x11, 0x1f, 0x10, 0x0e } },
    { 'f', { 0x06, 0x09, 0x08, 0x1c, 0x08, 0x08, 0x08 } },
    { 'g', { 0x00, 0x0f, 0x11, 0x11, 0x0f, 0x01, 0x0e } },
    { 'h', { 0x10, 0x10, 0x16, 0x19, 0x11, 0x11, 0x11 } },
    { '1', { 0x04, 0x0c, 0x04, 0x04, 0x04, 0x04, 0x0e } },
    { '2', { 0x0e, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1f } },
    { '3', { 0x1f, 0x02, 0x04, 0x02, 0x01, 0x11, 0x0e } },
    { '4', { 0x02, 0x06, 0x0a, 0x12, 0x1f, 0x02, 0x02 } },
    { '5', { 0x1f, 0x10, 0x1e, 0x01, 0x01, 0x11, 0x0e } },
    { '6', { 0x06, 0x08, 0x10, 0x1e, 0x11, 0x11, 0x0e } },
    { '7', { 0x1f, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08 } },
    { '8', { 0x0e, 0x11, 0x11, 0x0e, 0x11, 0x11, 0x0e } }
  };
  return dots;
}

///Draw a character in white on black, so that it can be read on any square
void draw_label(sf::RenderWindow& window, const char c, const int left, const int top)
{
  sf::RectangleShape background(sf::Vector2f(label_width, label_height));
  background.setPosition(left, top);
  background.setFillColor(sf::Color::Black);
  window.draw(background);

  sf::RectangleShape dot(sf::Vector2f(label_dot_size, label_dot_size));
  dot.setFillColor(sf::Color::White);
  const std::array<int, 7>& rows = get_label_dots().at(c);
  for (int y=0; y!=7; ++y)
  {
    for (int x=0; x!=5; ++x)
    {
      if ((rows[y] & (0x10 >> x)) == 0) continue;
      dot.setPosition(left + ((x + 1) * label_dot_size), top + ((y + 1) * label_dot_size));
      window.draw(dot);
    }
  }
}

} //~namespace

game_dialog::game_dialog(
  const int window_width,
  const int window_height
)
  : m_commands{},
    m_cursor_x{3},
    m_cursor_y(3),
    m_game{},
    m_game_state{game_state::start_turn},
    m_select_x{-1},
    m_select_y{-1},
    m_textures{},
    m_window_height{window_height},
    m_window_width{window_width}
{

}

void game_dialog::add_command(const command c)
{
  m_commands.insert(c);
}

void game_dialog::click_mouse(const int x, const int y)
{
  switch (m_game_state)
  {
    case game_state::player_1_won: return;
    case game_state::player_2_won: return;
    case game_state::playing: break;
    case game_state::start_turn: return;
  }

  //The board is drawn with square tiles, see draw_game
  const int block_size = std::min(m_window_width, m_window_height) / 8;

  if (m_game.get_whose_turn() == piece_color::white)
  {
    m_cursor_x = 0 + (x / block_size);
    m_cursor_y = 7 - (y / block_size);
  }
  else
  {
    m_cursor_x = 7 - (x / block_size);
    m_cursor_y = 0 + (y / block_size);
  }

  if (m_cursor_x < 0) m_cursor_x = 0;
  if (m_cursor_y < 0) m_cursor_y = 0;
  if (m_cursor_x > 7) m_cursor_x = 7;
  if (m_cursor_y > 7) m_cursor_y = 7;

  do_select(m_cursor_x, m_cursor_y);
}

void game_dialog::do_move()
{
  const int x1 = m_select_x;
  const int y1 = m_select_y;
  const int x2 = m_cursor_x;
  const int y2 = m_cursor_y;
  if (m_select_x == -1) return;
  if (m_cursor_x == -1) return;
  assert(x1 >=0);
  assert(x2 >=0);
  assert(x1 < 8);
  assert(x2 < 8);
  assert(y1 >=0);
  assert(y2 >=0);
  assert(y1 < 8);
  assert(y2 < 8);
  const chess_piece piece = m_game.GetBoard().GetPiece(x1,y1);
  assert(piece.IsNull()==false
    && "User must not be able to select an empty square do do a move from");
  const piece_type type = piece.GetType();
  const chess_piece victim = m_game.GetBoard().GetPiece(x2,y2);
  const bool capture = (victim.IsNull() ? false : true);
  const chess_move move(type,x1,y1,capture,x2,y2);
  this->do_move(move);
  m_select_x = -1;
  m_select_y = -1;
}

void game_dialog::do_move(const chess_move& move)
{
  if (!m_game.CanDoMove(move))
  {
    return;
  }

  //A -possibly deciding- move takes place
  m_game.DoMove(move);

  //Has someone won?
  if (m_game.IsGameOver())
  {
    m_game_state = m_game.GetWinner() == piece_color::white ? game_state::player_1_won : game_state::player_2_won;
    return;
  }

  //Go to the next turn
  m_game_state = game_state::start_turn;
  m_cursor_x = std::rand() % 8;
  m_cursor_y = std::rand() % 8;
}

void game_dialog::do_select(const int cursorX, const int cursorY)
{
  if ( m_select_x == -1
    && m_select_y == -1
    && m_game.GetBoard().GetPiece(cursorX,cursorY).IsNull()==false
    && m_game.GetBoard().GetPiece(cursorX,cursorY).GetColor() == m_game.get_whose_turn()
  )
  {
    //Nothing selected until now
    m_select_x = cursorX;
    m_select_y = cursorY;
  }
  else if (
       m_select_x != -1
    && m_select_y != -1
    && m_game.GetBoard().GetPiece(m_select_x,m_select_y).IsNull() == false
    && m_game.GetBoard().GetPiece(m_select_x,m_select_y).GetColor() == m_game.get_whose_turn()
    && m_game.GetBoard().GetPiece(cursorX,cursorY).IsNull() == false
    && m_game.GetBoard().GetPiece(cursorX,cursorY).GetColor() == m_game.get_whose_turn() )
  {
    //Selected a piece of own color and now selecting another piece
    //of own color
    m_select_x = cursorX;
    m_select_y = cursorY;
  }
  else
  {
    do_move();
  }
}

void game_dialog::draw(sf::RenderWindow& window)
{
  switch (m_game_state)
  {
    case game_state::player_1_won: draw_player_won(window, 1); break;
    case game_state::player_2_won: draw_player_won(window, 2); break;
    case game_state::playing: draw_game(window); break;
    case game_state::start_turn: draw_start_turn(window); break;
  }
}

void game_dialog::draw_game(sf::RenderWindow& window) const
{
  window.setTitle("SearchAndDestroyChess");
  const std::vector<std::vector<bool>> inSight = m_game.GetInSight();

  const double block_width  = static_cast<double>(m_window_width) / 8.0;
  const double block_height = static_cast<double>(m_window_height) / 8.0;
  const double block_size = std::min(block_width, block_height);
  const double scale_x = block_size / 129.0; //The images are 129x129
  const double scale_y = block_size / 129.0; //The images are 129x129
  //The CoordinatGetter transforms the coordinats of the board,
  //according to the player whose turn it is
  const coordinat_getter coordinatGetter(m_game.get_whose_turn());

  //Draw squares, question marks and pieces
  {
    const chess_board board = m_game.GetBoard();

    //Draw all squares on buffer (clearing it)
    for (int y=0; y!=8; ++y)
    {
      for (int x=0; x!=8; ++x)
      {
        const sf::Texture& t = m_textures.get_square((x + y) % 2 == 0
          ? piece_color::black
          : piece_color::white
        );
        sf::Sprite sprite;
        sprite.setTexture(t);
        sprite.setPosition(
          ( coordinatGetter.get_x(x) + 0 ) * block_size,
          ( coordinatGetter.get_y(y) + 0 ) * block_size
        );
        sprite.setScale( sf::Vector2f(scale_x, scale_y) );
        window.draw(sprite);
      }
    }

    //Draw all question marks and pieces
    for (int y=0; y!=8; ++y)
    {
      for (int x=0; x!=8; ++x)
      {
        //If there is nothing, t will be transparent :-)
        bool is_in_sight = inSight[y][x];
        if (!m_options.has_fog_of_war(get_whose_turn())) is_in_sight = true;
        const sf::Texture& t = get_texture(is_in_sight, board.GetPiece(x,y));
        sf::Sprite sprite;
        sprite.setTexture(t);
        sprite.setPosition(
          ( coordinatGetter.get_x(x) + 0 ) * block_size,
          ( coordinatGetter.get_y(y) + 0 ) * block_size
        );
        sprite.setScale( sf::Vector2f(scale_x, scale_y) );
        window.draw(sprite);
      }
    }
  }

  //Draw selected
  if (m_select_x != -1)
  {
    {
      //Draw selection cursor
      sf::RectangleShape s(sf::Vector2f(block_size, block_size));
      s.setPosition(
        sf::Vector2f(
          (coordinatGetter.get_x(m_select_x) + 0) * block_size,
          (coordinatGetter.get_y(m_select_y) + 0) * block_size
        )
      );
      s.setOutlineThickness(8);
      s.setOutlineColor(sf::Color::Blue);
      s.setFillColor(sf::Color::Transparent);
      window.draw(s);
    }

    //If a chesspiece is selected, draw the crosses on the areas which
    //are valid moves
    if (m_game.GetBoard().GetPiece(m_select_x, m_select_y).IsNull() == false)
    {
      const std::vector<chess_move> possibleMoves
        = m_game.GetBoard().GetAllValidMoves(m_select_x,m_select_y);
      typedef std::vector<chess_move>::const_iterator Iterator;
      const Iterator lastMove = possibleMoves.end();
      for (Iterator possibleMove = possibleMoves.begin();
        possibleMove != lastMove;
        ++possibleMove)
      {
        sf::RectangleShape s(sf::Vector2f(block_size, block_size));
        s.setFillColor(sf::Color(0,0,128,128));
        s.setPosition(
          sf::Vector2f(
            (coordinatGetter.get_x(possibleMove->x2) + 0) * block_size,
            (coordinatGetter.get_y(possibleMove->y2) + 0) * block_size
          )
        );
        window.draw(s);
      }
    }
  }

  //Draw cursor
  sf::RectangleShape s(sf::Vector2f(block_size, block_size));
  s.setPosition(
    sf::Vector2f(
      (coordinatGetter.get_x(m_cursor_x) + 0) * block_size,
      (coordinatGetter.get_y(m_cursor_y) + 0) * block_size
    )
  );
  s.setOutlineThickness(4);
  s.setOutlineColor(sf::Color::Red);
  s.setFillColor(sf::Color::Transparent);
  window.draw(s);

  if (m_options.shows_coordinates()) draw_coordinates(window);
  if (m_options.shows_captures()) draw_captures(window);
}

void game_dialog::draw_captures(sf::RenderWindow& window) const
{
  //A band over the middle of the board: the captured white pieces
  //are in the top row, the captured black pieces in the bottom row
  const int board_size = std::min(m_window_width, m_window_height);
  const int piece_size = board_size / 16; //Per color, at most 16 pieces can be captured
  const int top = (board_size / 2) - piece_size;
  sf::RectangleShape band(sf::Vector2f(board_size, 2 * piece_size));
  band.setPosition(0, top);
  band.setFillColor(sf::Color(128, 128, 128));
  window.draw(band);

  int n_white = 0;
  int n_black = 0;
  for (const chess_piece& piece: m_game.GetCaptures())
  {
    const bool is_white = piece.GetColor() == piece_color::white;
    int& column = is_white ? n_white : n_black;
    sf::Sprite sprite;
    sprite.setTexture(m_textures.get(piece.GetType(), piece.GetColor()));
    sprite.setPosition(column * piece_size, is_white ? top : top + piece_size);
    const double scale = piece_size / 129.0; //The images are 129x129
    sprite.setScale(sf::Vector2f(scale, scale));
    window.draw(sprite);
    ++column;
  }
}

void game_dialog::draw_coordinates(sf::RenderWindow& window) const
{
  const int block_size = std::min(m_window_width, m_window_height) / 8;
  const coordinat_getter coordinatGetter(m_game.get_whose_turn());
  for (int i=0; i!=8; ++i)
  {
    //The files, 'a' to 'h', are at the bottom right of the squares at the bottom
    draw_label(
      window,
      static_cast<char>('a' + i),
      ((coordinatGetter.get_x(i) + 1) * block_size) - label_width,
      (8 * block_size) - label_height
    );
    //The ranks, '1' to '8', are at the top left of the squares at the left
    draw_label(
      window,
      static_cast<char>('1' + i),
      0,
      coordinatGetter.get_y(i) * block_size
    );
  }
}

void game_dialog::draw_player_won(sf::RenderWindow& window, const int player) const
{
  assert(player == 1 || player == 2);
  window.setTitle(player == 1 ? "Player 1 won" : "Player 2 won");
  sf::RectangleShape r(sf::Vector2f(m_window_width, m_window_height));
  r.setPosition(0,0);
  r.setFillColor(sf::Color(128,128,128));
  window.draw(r);
}

void game_dialog::draw_start_turn(sf::RenderWindow& window) const
{
  window.setTitle("Press enter to start the next turn");
  sf::RectangleShape r(sf::Vector2f(m_window_width, m_window_height));
  r.setPosition(0,0);
  r.setFillColor(sf::Color(128,128,128));
  window.draw(r);
}


const sf::Texture& game_dialog::get_texture(
  const bool inSight,
  const chess_piece& piece) const
{
  //Visible?
  if (!inSight) return m_textures.get_question_mark();
  //Piece located there?
  //No piece present? Then return null
  if (piece.IsNull()) { return m_textures.get_transparent(); }
  //Piece present, draw a piece
  return m_textures.get(piece.GetType(), piece.GetColor());

}


void game_dialog::process_command(const command c)
{
  switch (c)
  {
    case command::left:
      if (m_game.get_whose_turn()==piece_color::white)
      {
        --m_cursor_x; if (m_cursor_x < 0) m_cursor_x = 0;
      }
      else
      {
        ++m_cursor_x; if (m_cursor_x > 7) m_cursor_x = 7;
      }
      break;
    case command::right:
      if (m_game.get_whose_turn()==piece_color::white)
      {
        ++m_cursor_x; if (m_cursor_x > 7) m_cursor_x = 7;
      }
      else
      {
        --m_cursor_x; if (m_cursor_x < 0) m_cursor_x = 0;
      }
      break;
    case command::down:
      if (m_game.get_whose_turn()==piece_color::white)
      {
        --m_cursor_y; if (m_cursor_y < 0) m_cursor_y = 0;
      }
      else
      {
        ++m_cursor_y; if (m_cursor_y > 7) m_cursor_y = 7;
      }
      break;
    case command::up:
      if (m_game.get_whose_turn()==piece_color::white)
      {
        ++m_cursor_y; if (m_cursor_y > 7) m_cursor_y = 7;
      }
      else
      {
        --m_cursor_y; if (m_cursor_y < 0) m_cursor_y = 0;
      }
      break;
    case command::select:
      do_select(m_cursor_x, m_cursor_y);
      break;
    case command::ok:
      //This happens by accident, when someone presses enter
      //for a new screen
      break;
    case command::toggle_coordinates:
      m_options.toggle_coordinates();
      break;
    case command::toggle_captures:
      m_options.toggle_captures();
      break;
    case command::toggle_fog:
      m_options.toggle_fog_of_war(m_game.get_whose_turn());
      break;
  }
}

void game_dialog::process_commands()
{
  switch (m_game_state)
  {
    case game_state::player_1_won: return;
    case game_state::player_2_won: return;
    case game_state::playing: break;
    case game_state::start_turn:
    {
      if (!m_commands.empty() && m_commands.count(command::ok))
      {
        m_game_state = game_state::playing;
        m_commands.clear();
      }
    }
    return;
  }

  for (const auto c: m_commands) process_command(c);
  m_commands.clear();
}


void game_dialog::tick()
{
  process_commands();
}

