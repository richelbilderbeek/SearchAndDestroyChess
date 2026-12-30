# History

## Version 4.0

2026-12-30.

- The board shows who is next and, at the end, who has won.
  Then, one can play again
- The game can be played with the mouse only
- A player can only castle with his/her own rook, that has never moved
- Only a pawn can be captured en passant: this was also possible
  with a queen or rook that moved to the same square
- When a player cannot do any move, the game is a draw
- The window can be resized
- There is a Windows version and a Debian package
- The game uses Qt instead of SFML, so that the same program
  runs on the desktop and in the browser.
  Qt has no joysticks, so the game cannot be played with these anymore.
  See [the last code that uses SFML](https://github.com/richelbilderbeek/SearchAndDestroyChess/tree/844245013d3303a42e60d6a8e06cb84858907b6a)

## Older versions

There is also a VCL version of SearchAndDestroyChess called
[SearchAndDestroyChess (VCL)](https://richelbilderbeek.github.io/SearchAndDestroyChessVcl/).

There was also a console/MS-DOS version of SearchAndDestroyChess
called SearchAndDestroyChessConsole,
programmed in [C++](https://github.com/richelbilderbeek/Cpp)
using the IDE [C++ Builder](https://github.com/richelbilderbeek/cpp/blob/master/content/CppBuilder.md) 6.0,
using the [STL](https://github.com/richelbilderbeek/cpp/blob/master/content/CppStl.md) and [Boost](https://github.com/richelbilderbeek/cpp/blob/master/content/CppBoost.md) libraries.

The notation rules in SearchAndDestroyChessConsole follow the regular algebraic notation,
except for the following:

- The piece's type must be written in capital. For example: `Nb1 c3`, instead of `nb1 c3`
- You must always specify where is piece comes from, so instead of `e4` you must write `e2 e4`
- You must correctly write whether a move is a capture or not:
  `Nb1 c3` when it is no capture, `Nb1xc3` when it is a capture
- Because a pawn is always promoted to a queen, you only need to write the pawn move. For example: `e7 e8`
- For castling use the standard `0-0-0` or `0-0` notation, instead of the incorrect `Ke1 g1`
