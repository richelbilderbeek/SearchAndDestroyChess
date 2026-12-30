# SearchAndDestroyChess

SearchAndDestroyChess is chess with a fog of war,
for two players at one computer,
and one of [Richèl Bilderbeek's games](https://richelbilderbeek.github.io/games).

![SearchAndDestroyChess, version 4.0](screenshots/SearchAndDestroyChess_4_0.png)

- [Play it in your browser](play.md)
  or at [itch.io](https://richelbilderbeek.itch.io/searchanddestroychess)
- [Download the Windows version](https://richelbilderbeek.github.io/SearchAndDestroyChess/searchanddestroychess_windows.zip): unzip it and run `searchanddestroychess.exe`
- [Download the Debian package](https://richelbilderbeek.github.io/SearchAndDestroyChess/searchanddestroychess.deb), for Debian 13 and Ubuntu 24.04 or newer:
  see [how to install it](#install-on-debian-and-ubuntu)
- [Build the game](build.md)

## How to play

You only see the squares where your pieces can move to.
Capture the king of the other player to win.

- [Rules](rules.md): what is different from chess
- [Gameplay](gameplay.md): how to take turns at one computer
- [Controls](controls.md): how to use the mouse and keyboard
- [Strategy](strategy.md): how to win

## Install on Debian and Ubuntu

Download and install the package:

```bash
wget https://richelbilderbeek.github.io/SearchAndDestroyChess/searchanddestroychess.deb
sudo apt install ./searchanddestroychess.deb
```

Then start SearchAndDestroyChess from the menu, or run `searchanddestroychess`.
To remove it again, run `sudo apt remove searchanddestroychess`.
