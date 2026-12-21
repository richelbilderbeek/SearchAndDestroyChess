#include "textures.h"
#include <cassert>
#include <stdexcept>

textures::textures()
  : m_question_mark{},
    m_square_dark{},
    m_square_light{},
    m_transparent{},
    m_bb{},
    m_kb{},
    m_nb{},
    m_pb{},
    m_qb{},
    m_rb{},
    m_bw{},
    m_kw{},
    m_nw{},
    m_pw{},
    m_qw{},
    m_rw{}
{
  { const bool s = m_question_mark.loadFromFile("../SearchAndDestroyChess/Sprites/qm.png"); assert(s); }
  { const bool s = m_square_dark.loadFromFile("../SearchAndDestroyChess/Sprites/d.png"); assert(s); }
  { const bool s = m_square_light.loadFromFile("../SearchAndDestroyChess/Sprites/l.png"); assert(s); }
  { const bool s = m_transparent.loadFromFile("../SearchAndDestroyChess/Sprites/t.png"); assert(s); }

  { const bool s = m_bb.loadFromFile("../SearchAndDestroyChess/Sprites/bb.png"); assert(s); }
  { const bool s = m_kb.loadFromFile("../SearchAndDestroyChess/Sprites/kb.png"); assert(s); }
  { const bool s = m_nb.loadFromFile("../SearchAndDestroyChess/Sprites/nb.png"); assert(s); }
  { const bool s = m_pb.loadFromFile("../SearchAndDestroyChess/Sprites/pb.png"); assert(s); }
  { const bool s = m_qb.loadFromFile("../SearchAndDestroyChess/Sprites/qb.png"); assert(s); }
  { const bool s = m_rb.loadFromFile("../SearchAndDestroyChess/Sprites/rb.png"); assert(s); }

  { const bool s = m_bw.loadFromFile("../SearchAndDestroyChess/Sprites/bw.png"); assert(s); }
  { const bool s = m_kw.loadFromFile("../SearchAndDestroyChess/Sprites/kw.png"); assert(s); }
  { const bool s = m_nw.loadFromFile("../SearchAndDestroyChess/Sprites/nw.png"); assert(s); }
  { const bool s = m_pw.loadFromFile("../SearchAndDestroyChess/Sprites/pw.png"); assert(s); }
  { const bool s = m_qw.loadFromFile("../SearchAndDestroyChess/Sprites/qw.png"); assert(s); }
  { const bool s = m_rw.loadFromFile("../SearchAndDestroyChess/Sprites/rw.png"); assert(s); }
}

const sf::Texture& textures::get_square(
  const piece_color c
) const
{
  return c == piece_color::white ? m_square_light : m_square_dark;
}

const sf::Texture& textures::get(
  const piece_type t,
  const piece_color c
) const
{
  const bool white{c == piece_color::white};
  switch(t)
  {
    case bishop: return white ? m_bw : m_bb;
    case king: return white ? m_kw : m_kb;
    case knight: return white ? m_nw : m_nb;
    case pawn: return white ? m_pw : m_pb;
    case queen: return white ? m_qw : m_qb;
    default: break;
  }
  assert(t == rook);
  return white ? m_rw : m_rb;
}
