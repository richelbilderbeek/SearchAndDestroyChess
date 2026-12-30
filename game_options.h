#ifndef GAME_OPTIONS_H
#define GAME_OPTIONS_H

#include "piece_color.h"

class game_options
{
public:
  game_options();

  /// Determine if a player has a fog of war
  bool has_fog_of_war(const piece_color& player) const noexcept;

  /// Remove the fog of war of a player if there is any, bring it back otherwise
  void toggle_fog_of_war(const piece_color& player) noexcept;

  /// Determine if the coordinates of the squares are shown
  bool shows_coordinates() const noexcept { return m_shows_coordinates; }

  /// Show the coordinates of the squares if these are hidden, hide these otherwise
  void toggle_coordinates() noexcept { m_shows_coordinates = !m_shows_coordinates; }

  /// Determine if the captured pieces are shown
  bool shows_captures() const noexcept { return m_shows_captures; }

  /// Show the captured pieces if these are hidden, hide these otherwise
  void toggle_captures() noexcept { m_shows_captures = !m_shows_captures; }

  private:
  bool m_black_sees_fog = true;
  bool m_shows_captures = false;
  bool m_shows_coordinates = false;
  bool m_white_sees_fog = true;
};

#endif // GAME_OPTIONS_H
