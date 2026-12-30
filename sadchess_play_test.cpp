// Tests that play many games, on the board and via the dialog
#include <cstdlib>
#include <random>

#include <SFML/Graphics.hpp>
#include <boost/test/unit_test.hpp>

#include "chess_board.h"
#include "command.h"
#include "game.h"
#include "game_dialog.h"

namespace {

///All valid moves of the player whose turn it is
std::vector<chess_move> CollectMoves(const chess_game& g)
{
  std::vector<chess_move> moves;
  for (int x = 0; x != 8; ++x)
  {
    for (int y = 0; y != 8; ++y)
    {
      const chess_piece p{g.GetBoard().GetPiece(x, y)};
      if (p.IsNull() || p.GetColor() != g.get_whose_turn()) continue;
      for (const chess_move& m: g.GetBoard().GetAllValidMoves(x, y))
      {
        if (g.CanDoMove(m)) moves.push_back(m);
      }
    }
  }
  return moves;
}

} //~namespace

BOOST_AUTO_TEST_CASE(sadchess_random_games_are_played_to_the_end)
{
  std::mt19937 rng(42);
  for (int i = 0; i != 200; ++i)
  {
    chess_game g;
    for (int move = 0; move != 1000 && !g.IsGameOver(); ++move)
    {
      g.GetInSight();
      const std::vector<chess_move> moves{CollectMoves(g)};
      if (moves.empty()) break;
      g.DoMove(moves[rng() % moves.size()]);
    }
    if (g.IsGameOver()) g.GetWinner();
  }
}

BOOST_AUTO_TEST_CASE(sadchess_coordinates_can_be_shown_and_hidden)
{
  sf::RenderWindow window(sf::VideoMode(640, 640), "test");
  game_dialog d(640, 640);
  d.add_command(command::ok);
  d.tick();
  BOOST_CHECK(!d.get_options().shows_coordinates());
  d.add_command(command::toggle_coordinates);
  d.tick();
  BOOST_CHECK(d.get_options().shows_coordinates());
  d.draw(window);
  d.add_command(command::toggle_coordinates);
  d.tick();
  BOOST_CHECK(!d.get_options().shows_coordinates());
}

BOOST_AUTO_TEST_CASE(sadchess_captures_are_remembered)
{
  chess_game g;
  const auto move = [&g](const int x1, const int y1, const int x2, const int y2)
  {
    const chess_piece piece{g.GetBoard().GetPiece(x1, y1)};
    const bool is_capture{!g.GetBoard().GetPiece(x2, y2).IsNull()};
    const chess_move m(piece.GetType(), x1, y1, is_capture, x2, y2);
    BOOST_REQUIRE(g.CanDoMove(m));
    g.DoMove(m);
  };
  move(4, 1, 4, 3); //e4
  move(3, 6, 3, 4); //d5
  BOOST_CHECK(g.GetCaptures().empty());
  move(4, 3, 3, 4); //exd5
  BOOST_REQUIRE_EQUAL(1, g.GetCaptures().size());
  BOOST_CHECK(g.GetCaptures().back() == chess_piece(piece_color::black, pawn));
  move(3, 7, 3, 4); //Qxd5
  BOOST_REQUIRE_EQUAL(2, g.GetCaptures().size());
  BOOST_CHECK(g.GetCaptures().back() == chess_piece(piece_color::white, pawn));
}

BOOST_AUTO_TEST_CASE(sadchess_en_passant_is_a_capture)
{
  chess_game g;
  const auto move = [&g](const int x1, const int y1, const int x2, const int y2)
  {
    for (const chess_move& m: g.GetBoard().GetAllValidMoves(x1, y1))
    {
      if (m.x2 != x2 || m.y2 != y2) continue;
      g.DoMove(m);
      return;
    }
    BOOST_FAIL("Move is not valid");
  };
  move(4, 1, 4, 3); //e4
  move(0, 6, 0, 5); //a6
  move(4, 3, 4, 4); //e5
  move(3, 6, 3, 4); //d5
  move(4, 4, 3, 5); //exd6, en passant
  BOOST_REQUIRE_EQUAL(1, g.GetCaptures().size());
  BOOST_CHECK(g.GetCaptures().back() == chess_piece(piece_color::black, pawn));
  BOOST_CHECK(g.GetBoard().GetPiece(3, 4).IsNull());
}

BOOST_AUTO_TEST_CASE(sadchess_captures_can_be_shown_and_hidden)
{
  game_options options;
  BOOST_CHECK(!options.shows_captures());
  options.toggle_captures();
  BOOST_CHECK(options.shows_captures());
  options.toggle_captures();
  BOOST_CHECK(!options.shows_captures());
}

BOOST_AUTO_TEST_CASE(sadchess_fog_can_be_removed_per_player)
{
  sf::RenderWindow window(sf::VideoMode(640, 640), "test");
  game_dialog d(640, 640);
  d.add_command(command::ok);
  d.tick();
  BOOST_CHECK(d.get_options().has_fog_of_war(piece_color::white));
  BOOST_CHECK(d.get_options().has_fog_of_war(piece_color::black));
  d.add_command(command::toggle_fog); //White has the first turn
  d.tick();
  BOOST_CHECK(!d.get_options().has_fog_of_war(piece_color::white));
  BOOST_CHECK(d.get_options().has_fog_of_war(piece_color::black));
  d.draw(window);
  d.add_command(command::toggle_fog);
  d.tick();
  BOOST_CHECK(d.get_options().has_fog_of_war(piece_color::white));

  game_options options;
  options.toggle_fog_of_war(piece_color::black);
  BOOST_CHECK(options.has_fog_of_war(piece_color::white));
  BOOST_CHECK(!options.has_fog_of_war(piece_color::black));
}

BOOST_AUTO_TEST_CASE(sadchess_dialog_is_played_with_mouse_and_commands)
{
  std::srand(42);
  sf::RenderWindow window(sf::VideoMode(640, 640), "test");
  std::mt19937 rng(42);
  for (int game = 0; game != 5; ++game)
  {
    game_dialog d(640, 640);
    d.draw(window); //Start of turn
    d.click_mouse(1, 1); //Ignored before the turn starts
    for (int i = 0; i != 100000; ++i)
    {
      d.add_command(command::ok);
      d.tick();
      if (i % 100 == 0) d.draw(window);
      switch (rng() % 9)
      {
        case 0: d.add_command(command::left); break;
        case 1: d.add_command(command::right); break;
        case 2: d.add_command(command::up); break;
        case 3: d.add_command(command::down); break;
        case 4: d.add_command(command::select); break;
        case 5: d.add_command(command::toggle_captures); break;
        default:
          d.click_mouse(static_cast<int>(rng() % 700) - 30, static_cast<int>(rng() % 700) - 30);
      }
      d.tick();
    }
    d.draw(window);
    d.click_mouse(1, 1);
  }
}
