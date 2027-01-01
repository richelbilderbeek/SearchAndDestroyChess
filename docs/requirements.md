<!-- markdownlint-disable MD013 --><!-- Tables cannot be split up over lines, hence will break 80 characters per line -->

# Requirements

These are the requirements of SearchAndDestroyChess.
The status of a requirement is 'Done' or 'To do'.
Its proof links to the proof that it is done, or to its GitHub issue.

## 1. Requirements

The requirements of these requirements.

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R1.1 | All requirements are kept in `docs/requirements.md`, in a table for each section | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L187) |
| R1.1.1 | A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof' | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L195) |
| R1.1.2 | The status of a requirement is 'Done' or 'To do' | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L204) |
| R1.1.3 | The 'Proof' column links to one or more pieces of proof that the requirement is done: a test in the code, a screenshot or a GitHub issue that has been closed with success | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L213) |
| R1.1.4 | The pieces of proof are numbered, e.g. '1, 2, 3' | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L227) |
| R1.1.5 | The proof for a requirement with the 'To do' status always links to a GitHub issue | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L240) |
| R1.2 | Each requirement has a number, `Ra.b`, where `a` is its section and `b` its place in the section (and `Ra.b.c` for a part of a requirement) | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L249) |
| R1.2.1 | Each requirement that is done, and can be tested by code, is tested by one minimal test, of which the documentation says which requirement it tests, such as `/// Tests R1.2: ...` | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L259) |
| R1.3 | The section headings are numbered successively, starting at 1, such as '1. Requirements'. The requirements of a section start with the number of their section, such as `R1.`, and are numbered successively, as are their parts | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L274) |
| R1.4 | When a requirement mentions another section, such as [the screen](#4-screen) or [the website](#8-website), it links to that section | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L299) |

## 2. Game

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R2.1 | SearchAndDestroyChess is chess with a fog of war, for two players at one computer | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L325) |
| R2.2 | The goal is to capture the king of the other player | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L331) |
| R2.3 | The game is played with the mouse, the keyboard or both | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L342) |
| R2.4 | The goal of the game is to be simple and fun and not too serious | Done | [1](screenshots/SearchAndDestroyChess_4_0.png) |
| R2.5 | Two players can play the game over a network | To do | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/issues/4) |

## 3. Rules

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R3.1 | The game starts with the pieces at their usual places. White starts, after which the players take turns | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L371) |
| R3.2 | The pieces move and capture as in chess | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L396) |
| R3.3 | A player only sees the squares where his/her pieces are and where these can move to. The other squares are in the fog | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L418), [2](screenshots/SearchAndDestroyChess_4_0.png) |
| R3.4 | A pawn also sees the squares it could capture at, and the square in front of it | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L450), [2](screenshots/SearchAndDestroyChess_4_0.png) |
| R3.5 | There is no check, nor checkmate: a player wins by capturing the king. This is because a king can be in check without knowing it | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L466) |
| R3.6 | A king can castle as in chess, and also when it is in check or moves through attacked squares | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L483) |
| R3.7 | A pawn can capture en passant as in chess. A pawn that can be captured en passant is visible to the pawn that can do so | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L528) |
| R3.8 | A pawn that reaches the other side of the board becomes a queen | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L554) |
| R3.9 | When a player cannot do any move, the game is a draw | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L563) |

## 4. Screen

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R4.1 | Before each turn, the board is hidden, until the next player presses Enter or clicks. The text shows who is next and who must look away | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L576), [2](screenshots/SearchAndDestroyChessTurn_4_0.png) |
| R4.2 | Clicking twice to do a move does not start the turn of the other player | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L601) |
| R4.3 | The player whose turn it is has his/her pieces at the bottom | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L616) |
| R4.4 | A square in the fog shows a question mark | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L627), [2](screenshots/SearchAndDestroyChess_4_0.png) |
| R4.5 | A click, Space, Q or E selects a piece, or moves the selected piece. The selected piece has a blue outline and the squares it can move to are darker | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L642), [2](screenshots/SearchAndDestroyChess_4_0.png) |
| R4.6 | The cursor is a red outline, that is moved with the arrow keys or with W, A, S and D | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L679), [2](screenshots/SearchAndDestroyChess_4_0.png) |
| R4.7 | After a move, the cursor is put at a random place, so that the other player does not know where it was | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L718) |
| R4.8 | Pressing C shows or hides the coordinates of the squares | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L731), [2](screenshots/coordinates.png) |
| R4.9 | Pressing F removes the fog or brings it back, only for the player whose turn it is | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L763), [2](screenshots/without_fog.png) |
| R4.10 | Pressing P shows or hides the captured pieces | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L788), [2](screenshots/captures.png) |
| R4.11 | At the end, the whole board and the winner are shown. Then, Enter or a click starts a new game | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L812), [2](screenshots/SearchAndDestroyChessWinner_4_0.png) |
| R4.12 | The board is square and scales to the size of the window | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L830) |

## 5. Technical

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R5.1 | The code is at <https://github.com/richelbilderbeek/SearchAndDestroyChess> | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L845) |
| R5.2 | Written in C++17 | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L851) |
| R5.3 | The game uses Qt 6 | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L857) |
| R5.4 | The game is free software, with the GPL 3.0 license | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L864) |
| R5.5 | SearchAndDestroyChess has a 100% code coverage | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L871) |
| R5.6 | Each requirement that can be tested by code, must be tested by code. Such requirements provide proof by a direct link to the test with which the requirement is tested | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L890) |

## 6. Platforms and release

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R6.1 | The game is cross-platform: it runs on Linux and Windows | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L904) |
| R6.2 | The Windows version can be downloaded and runs without installing Qt | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L911) |
| R6.3 | The game can be played in a web browser | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L918) |
| R6.4 | The game can be played on [itch.io](https://richelbilderbeek.itch.io/searchanddestroychess) | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L925) |
| R6.5 | Every change to the game is uploaded to itch.io automatically | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L931) |
| R6.6 | The game can be downloaded as a Debian package, for Debian 13 and Ubuntu 24.04 or newer | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L938) |

## 7. Continuous integration

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R7.1 | A CI script checks that the game builds and that its tests pass | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L946) |
| R7.2 | A CI script checks that the code coverage is 100% | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L953) |
| R7.3 | A CI script checks that the desktop versions start and keep running | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L959) |
| R7.4 | A CI script checks that the browser version works, by playing it in a browser | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L965) |
| R7.5 | A CI script checks the style of all Markdown files | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L971) |
| R7.6 | A CI script checks the spelling of all Markdown files | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L977) |
| R7.7 | A CI script checks for broken links | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L983) |
| R7.8 | A CI script checks that the Debian package installs, runs and uninstalls on clean Debian and Ubuntu systems | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L989) |
| R7.9 | The game's code coverage is displayed as a badge in the root `README.md` file | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L1000) |

## 8. Website

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R8.1 | There is a Zensical website about the game, that is updated by a CI script | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L1008) |
| R8.2 | The 'Play' page has the game, playable in the browser | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L1015) |
| R8.3 | The 'Devlog' page has the posts of the devlog on itch.io, newest first | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L1022) |
| R8.4 | The visitors of each page are counted with GoatCounter, without using cookies | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L1030) |
| R8.5 | The website has a page called 'Screenshots', which shows screenshots of new features in later releases | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L1037), [2](screenshots/SearchAndDestroyChess_4_0.png) |
| R8.6 | The website of the game matches the theme of the game and uses in-game sprites as elements of that theme | Done | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main/searchanddestroychess_test.cpp#L1054), [2](screenshots/website.png) |
| R8.7 | Upon a new release, the devlog post is posted to LinkedIn | To do | [1](https://github.com/richelbilderbeek/SearchAndDestroyChess/issues/11) |

<!-- markdownlint-enable MD013 -->
