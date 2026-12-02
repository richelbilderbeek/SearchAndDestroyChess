# History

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
