// The test of each requirement of SearchAndDestroyChess, see docs/requirements.md
#include <QtTest>

#include <algorithm>
#include <functional>
#include <random>
#include <set>

#include <QDir>
#include <QFile>
#include <QImage>
#include <QRegularExpression>

#include "chessgame.h"
#include "qtchesswindow.h"

namespace {

/// Read a file in the repository, found from the current folder
QByteArray read_bytes(const QString& filename)
{
  QDir folder{QDir::current()};
  while (!folder.exists("docs/requirements.md"))
  {
    if (!folder.cdUp()) throw std::runtime_error("Run in the repository");
  }
  QFile file{folder.filePath(filename)};
  if (!file.open(QIODevice::ReadOnly))
  {
    throw std::runtime_error("Cannot read " + filename.toStdString());
  }
  return file.readAll();
}

/// Read a text file in the repository
QString read(const QString& filename) { return QString::fromUtf8(read_bytes(filename)); }

/// A row in a table of requirements
struct requirement
{
  QString id;
  QString text;
  QString status;
  QString proof;
};

QList<requirement> read_requirements()
{
  QList<requirement> requirements;
  const QRegularExpression row(R"(^\| (R\d\S*) \| (.*) \| ([^|]*) \| ([^|]*) \|$)");
  for (const QString& line: read("docs/requirements.md").split('\n'))
  {
    const auto match = row.match(line);
    if (match.hasMatch())
    {
      requirements.push_back(
        {match.captured(1), match.captured(2), match.captured(3), match.captured(4)}
      );
    }
  }
  return requirements;
}

/// All first captures of a regular expression in a text
QStringList find_all(const QString& text, const QString& pattern)
{
  QStringList found;
  const QRegularExpression regex(pattern, QRegularExpression::MultilineOption);
  for (const auto& match: regex.globalMatch(text)) found << match.captured(1);
  return found;
}

/// The section headings, without '## '
QStringList read_headings()
{
  return find_all(read("docs/requirements.md"), "^## (.*)$");
}

/// The requirements that cannot be tested by code, for example because these are
/// a matter of taste. These have another kind of proof, such as a closed GitHub issue
const std::set<QString> untestable_requirements{"R2.4"};

/// Where a requirement is tested, as 'filename#Lline'
std::multimap<QString, QString> find_requirement_tests()
{
  std::multimap<QString, QString> tests;
  const QRegularExpression documentation(R"(^ */// Tests (R[\d.]*\d): )");
  const QStringList lines{read("searchanddestroychess_test.cpp").split('\n')};
  for (int i = 0; i != lines.size(); ++i)
  {
    const auto match = documentation.match(lines[i]);
    if (match.hasMatch())
    {
      tests.insert({match.captured(1), "searchanddestroychess_test.cpp#L" + QString::number(i + 1)});
    }
  }
  return tests;
}

using Rows = std::vector<std::string>;

/// Convert the name of a square, such as 'e4', to that square
Square to_square(const std::string& name)
{
  return {name.at(0) - 'a', name.at(1) - '1'};
}

/// Do moves, such as 'e2e4'
void do_moves(ChessGame& game, const std::vector<std::string>& moves)
{
  for (const std::string& move: moves) game.do_move(to_square(move.substr(0, 2)), to_square(move.substr(2)));
}

bool can_move(const ChessGame& game, const std::string& move)
{
  return game.can_move(to_square(move.substr(0, 2)), to_square(move.substr(2)));
}

bool is_in_sight(const ChessGame& game, const std::string& square)
{
  return game.is_in_sight(to_square(square));
}

/// Is this piece at this square?
bool has_piece(const ChessGame& game, const std::string& square, const Color color, const PieceType type)
{
  return game.get_piece(to_square(square)) == Piece{color, type};
}

/// Count the ways in which the next moves can be done
int count_moves(const ChessGame& game, const int n_moves)
{
  if (n_moves == 0) return 1;
  int n{0};
  for (const Square& from: get_all_squares())
  {
    if (!game.is_own_piece(from)) continue;
    for (const Square& to: game.get_moves(from))
    {
      ChessGame next{game};
      next.do_move(from, to);
      n += count_moves(next, n_moves - 1);
    }
  }
  return n;
}

void click(QtChessWindow& window, const Square& square)
{
  QTest::mouseClick(&window, Qt::LeftButton, Qt::NoModifier, window.get_rect(square).center().toPoint());
}

/// Start the turn and do a move with the mouse
void play(QtChessWindow& window, const std::string& move)
{
  QTest::keyClick(&window, Qt::Key_Return);
  click(window, to_square(move.substr(0, 2)));
  click(window, to_square(move.substr(2)));
}

/// The color of a square, near its top left corner. The outlines are not there
QColor get_color(QtChessWindow& window, const Square& square)
{
  const QRectF rect{window.get_rect(square)};
  const QPointF shift(0.16 * rect.width(), 0.16 * rect.height());
  return window.grab().toImage().pixelColor((rect.topLeft() + shift).toPoint());
}

/// The color of the outline of a square
QColor get_outline(QtChessWindow& window, const Square& square)
{
  const QRectF rect{window.get_rect(square)};
  return window.grab().toImage().pixelColor(QPointF(rect.center().x(), rect.top() + 2.0).toPoint());
}

const QColor fog_color(204, 204, 204);


} // namespace

class searchanddestroychess_test : public QObject
{
  Q_OBJECT

private slots:

  /// Tests R1.1: All requirements are kept in `docs/requirements.md`, in a table for each section
  void requirements_are_in_a_table_per_section()
  {
    QVERIFY(!read_requirements().isEmpty());
    const QStringList tables{find_all(read("docs/requirements.md"), R"(^(\| ID \|.*)$)")};
    QCOMPARE(tables.size(), read_headings().size());
  }

  /// Tests R1.1.1: A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof'
  void requirements_tables_have_the_same_columns()
  {
    for (const QString& header: find_all(read("docs/requirements.md"), R"(^(\| ID \|.*)$)"))
    {
      QCOMPARE(header, QString("| ID | Requirement | Status | Proof |"));
    }
  }

  /// Tests R1.1.2: The status of a requirement is 'Done' or 'To do'
  void requirements_have_a_valid_status()
  {
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(r.status == "Done" || r.status == "To do", qPrintable(r.id));
    }
  }

  /// Tests R1.1.3: The proof is a test, a screenshot or a GitHub issue
  void requirements_have_valid_proof()
  {
    const QRegularExpression valid(
      R"(^(https://github\.com/richelbilderbeek/SearchAndDestroyChess/(blob/main/searchanddestroychess_test\.cpp#L\d+|issues/\d+)|(screenshots/)?\w+\.png)$)"
    );
    for (const requirement& r: read_requirements())
    {
      const QStringList links{find_all(r.proof, R"(\[\d+\]\(([^)]*)\))")};
      QVERIFY2(!links.isEmpty(), qPrintable(r.id));
      for (const QString& link: links) QVERIFY2(valid.match(link).hasMatch(), qPrintable(r.id));
    }
  }

  /// Tests R1.1.4: The pieces of proof are numbered, e.g. '1, 2, 3'
  void requirements_proof_is_numbered()
  {
    for (const requirement& r: read_requirements())
    {
      const QStringList numbers{find_all(r.proof, R"(\[([^\]]*)\])")};
      for (int i = 0; i != numbers.size(); ++i)
      {
        QVERIFY2(numbers[i] == QString::number(i + 1), qPrintable(r.id));
      }
    }
  }

  /// Tests R1.1.5: The proof for a requirement with the 'To do' status always links to a GitHub issue
  void requirements_to_do_have_an_issue()
  {
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(r.status == "Done" || r.proof.contains("/issues/"), qPrintable(r.id));
    }
  }

  /// Tests R1.2: Each requirement has a number, `Ra.b` or `Ra.b.c`
  void requirements_have_a_number()
  {
    const QRegularExpression number(R"(^R\d+\.\d+(\.\d+)?$)");
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(number.match(r.id).hasMatch(), qPrintable(r.id));
    }
  }

  /// Tests R1.2.1: Each requirement that is done, and can be tested by code, is tested by one test
  void requirements_are_tested_by_one_test()
  {
    const auto tests = find_requirement_tests();
    std::set<QString> ids;
    for (const requirement& r: read_requirements())
    {
      ids.insert(r.id);
      if (r.status != "Done") continue;
      const std::size_t n_tests{untestable_requirements.count(r.id) ? 0u : 1u};
      QVERIFY2(tests.count(r.id) == n_tests, qPrintable(r.id));
    }
    for (const auto& test: tests) QVERIFY2(ids.count(test.first) == 1, qPrintable(test.first));
  }

  /// Tests R1.3: The sections, requirements and their parts are numbered successively
  void requirements_are_numbered_successively()
  {
    int section{0};
    int place{0};
    int part{0};
    for (const QString& line: read("docs/requirements.md").split('\n'))
    {
      if (line.startsWith("## "))
      {
        ++section;
        place = 0;
        QVERIFY2(line.startsWith(QString("## %1. ").arg(section)), qPrintable(line));
      }
      const QStringList ids{find_all(line, R"(^\| (R\d\S*) \|)")};
      if (ids.isEmpty()) continue;
      const bool is_part{ids[0].count('.') == 2};
      part = is_part ? part + 1 : 0;
      if (!is_part) ++place;
      QString expected{QString("R%1.%2").arg(section).arg(place)};
      if (is_part) expected += QString(".%1").arg(part);
      QCOMPARE(ids[0], expected);
    }
  }

  /// Tests R1.4: When a requirement mentions another section, it links to that section
  void requirements_link_to_other_sections()
  {
    QStringList anchors;
    for (const QString& heading: read_headings())
    {
      anchors << heading.toLower().remove(QRegularExpression("[^a-z0-9 ]")).replace(' ', '-');
    }
    // The names of sections, with the number of that section
    const std::map<QString, QString> names{{"the screen", "R4."}, {"the website", "R8."}};
    for (const requirement& r: read_requirements())
    {
      for (const QString& anchor: find_all(r.text, R"(\]\(#([^)]*)\))"))
      {
        QVERIFY2(anchors.contains(anchor), qPrintable(r.id + ": " + anchor));
      }
      QString without_links{r.text.toLower()};
      without_links.remove(QRegularExpression(R"(\[[^\]]*\]\(#[^)]*\))"));
      for (const auto& name: names)
      {
        if (r.id.startsWith(name.second)) continue;
        QVERIFY2(!without_links.contains(name.first), qPrintable(r.id + ": " + name.first));
      }
    }
  }

  /// Tests R2.1: SearchAndDestroyChess is chess with a fog of war, for two players at one computer
  void game_is_chess_with_a_fog_of_war()
  {
    QVERIFY(read("docs/README.md").contains("SearchAndDestroyChess is chess with a fog of war,\nfor two players at one computer"));
  }

  /// Tests R2.2: The goal is to capture the king of the other player
  void goal_is_to_capture_the_king()
  {
    ChessGame game;
    do_moves(game, {"e2e4", "f7f6", "d1h5", "a7a6"});
    QVERIFY(game.get_state() == State::playing);
    do_moves(game, {"h5e8"});
    QVERIFY(game.get_state() == State::white_has_won);
    QVERIFY(!can_move(game, "e8d8"));
  }

  /// Tests R2.3: The game is played with the mouse, the keyboard or both
  void game_is_played_with_mouse_and_keyboard()
  {
    QtChessWindow window;
    // With the mouse
    click(window, {0, 0});
    click(window, to_square("d2"));
    click(window, to_square("d4"));
    QVERIFY(window.get_game().get_piece(to_square("d4")).has_value());
    // With the keyboard: black has a piece selected at the row of its pawns, then moves it
    QTest::keyClick(&window, Qt::Key_Enter);
    for (int i = 0; i != 8; ++i) QTest::keyClick(&window, Qt::Key_Down);
    QTest::keyClick(&window, Qt::Key_Up);
    QTest::keyClick(&window, Qt::Key_Space);
    QTest::keyClick(&window, Qt::Key_Up);
    QTest::keyClick(&window, Qt::Key_Space);
    QVERIFY(window.get_game().get_current_player() == Color::white);
    // A key or a click that has no use does nothing
    QTest::keyClick(&window, Qt::Key_X);
    QVERIFY(window.get_page() == Page::next_turn);
    QTest::keyClick(&window, Qt::Key_Enter);
    QTest::keyClick(&window, Qt::Key_X);
    window.resize(400, 200);
    const Square cursor{window.get_cursor()};
    QTest::mouseClick(&window, Qt::LeftButton, Qt::NoModifier, QPoint(10, 10));
    QVERIFY(window.get_cursor() == cursor);
    QVERIFY(!window.get_selected());
  }

  /// Tests R3.1: The game starts with the pieces at their usual places. White starts, after which the players take turns
  void pieces_start_at_their_usual_places()
  {
    ChessGame game;
    const std::vector<PieceType> types{
      PieceType::rook, PieceType::knight, PieceType::bishop, PieceType::queen,
      PieceType::king, PieceType::bishop, PieceType::knight, PieceType::rook
    };
    for (int x = 0; x != 8; ++x)
    {
      QVERIFY(game.get_piece({x, 0}) == (Piece{Color::white, types[x]}));
      QVERIFY(game.get_piece({x, 1}) == (Piece{Color::white, PieceType::pawn}));
      for (int y = 2; y != 6; ++y) QVERIFY(!game.get_piece({x, y}));
      QVERIFY(game.get_piece({x, 6}) == (Piece{Color::black, PieceType::pawn}));
      QVERIFY(game.get_piece({x, 7}) == (Piece{Color::black, types[x]}));
    }
    QVERIFY(game.get_current_player() == Color::white);
    QVERIFY(!can_move(game, "e7e5"));
    do_moves(game, {"e2e4"});
    QVERIFY(game.get_current_player() == Color::black);
    QVERIFY(!can_move(game, "d2d4"));
    do_moves(game, {"e7e5"});
    QVERIFY(game.get_current_player() == Color::white);
  }

  /// Tests R3.2: The pieces move and capture as in chess
  void pieces_move_as_in_chess()
  {
    // These are known numbers, without a king in check
    QCOMPARE(count_moves(ChessGame(), 1), 20);
    QCOMPARE(count_moves(ChessGame(), 2), 400);
    QCOMPARE(count_moves(ChessGame(), 3), 8902);
    // The number of moves of a piece at d4 at an empty board
    for (const auto& [piece, n]: std::map<char, std::size_t>{{'K', 8}, {'Q', 27}, {'R', 14}, {'B', 13}, {'N', 8}, {'P', 1}})
    {
      const std::string row{"..." + std::string(1, piece) + "...."};
      const std::string empty{"........"};
      const ChessGame game({empty, empty, empty, empty, row, empty, empty, empty}, Color::white);
      QCOMPARE(game.get_moves(to_square("d4")).size(), n);
    }
    // A pawn only captures sideways
    const ChessGame game({"k.......", "........", "........", ".pppp...", "..P.....", "........", "........", "K......."}, Color::white);
    QVERIFY(can_move(game, "c4b5"));
    QVERIFY(can_move(game, "c4d5"));
    QVERIFY(!can_move(game, "c4c5"));
  }

  /// Tests R3.3: A player only sees the squares where his/her pieces are and where these can move to. The other squares are in the fog
  void player_only_sees_what_the_pieces_see()
  {
    ChessGame game;
    std::mt19937 rng(42);
    for (int i = 0; i != 200 && game.get_state() == State::playing; ++i)
    {
      std::vector<std::pair<Square, Square>> moves;
      std::set<std::pair<int, int>> visible;
      for (const Square& from: get_all_squares())
      {
        if (!game.is_own_piece(from)) continue;
        visible.insert({from.x, from.y});
        for (const Square& to: game.get_moves(from))
        {
          moves.push_back({from, to});
          visible.insert({to.x, to.y});
        }
      }
      for (const auto& [x, y]: visible) QVERIFY(game.is_in_sight({x, y}));
      const auto& [from, to]{moves[rng() % moves.size()]};
      game.do_move(from, to);
    }
    // Without pawns, there is nothing else to be seen
    const ChessGame rook({"k.......", "........", "........", "...p....", "........", "........", "........", "K..R...."}, Color::white);
    const std::vector<Square> squares{get_all_squares()};
    QCOMPARE(std::count_if(squares.begin(), squares.end(), [&](const Square& s) { return rook.is_in_sight(s); }), 14);
    QVERIFY(is_in_sight(rook, "d5"));
    QVERIFY(!is_in_sight(rook, "d6"));
    QVERIFY(!is_in_sight(rook, "a8"));
  }

  /// Tests R3.4: A pawn also sees the squares it could capture at, and the square in front of it
  void pawn_sees_where_it_could_capture()
  {
    const Rows rows{"k.......", "........", "........", "..p.....", "..P.....", "........", "........", "K......."};
    const ChessGame white(rows, Color::white);
    for (const std::string square: { "b5", "c5", "d5" }) QVERIFY(is_in_sight(white, square));
    for (const std::string square: { "a5", "c6", "e5" }) QVERIFY(!is_in_sight(white, square));
    const ChessGame black(rows, Color::black);
    for (const std::string square: { "b4", "c4", "d4" }) QVERIFY(is_in_sight(black, square));
    // A pawn at its first place sees two squares ahead, except when there is something in front of it
    const ChessGame start({"k.......", "........", "........", "........", "..p..p..", ".....p..", "..P..P..", "K......."}, Color::white);
    QVERIFY(is_in_sight(start, "c4"));
    QVERIFY(is_in_sight(start, "f3"));
    QVERIFY(!is_in_sight(start, "f4"));
  }

  /// Tests R3.5: There is no check, nor checkmate: a player wins by capturing the king. This is because a king can be in check without knowing it
  void player_wins_by_capturing_the_king()
  {
    ChessGame game({"k.......", "........", "........", "........", "........", "........", "........", "K.....Rr"}, Color::black);
    // A king may stay in check and may move next to the other king
    do_moves(game, {"h1h2", "g1g8"});
    QVERIFY(game.get_state() == State::playing);
    do_moves(game, {"h2h1"});
    QVERIFY(game.get_state() == State::playing);
    ChessGame white{game};
    do_moves(white, {"g8a8"});
    QVERIFY(white.get_state() == State::white_has_won);
    ChessGame black{game};
    do_moves(black, {"g8g7", "h1a1"});
    QVERIFY(black.get_state() == State::black_has_won);
  }

  /// Tests R3.6: A king can castle as in chess, and also when it is in check or moves through attacked squares
  void king_can_castle()
  {
    const Rows rows{"r...k..r", "........", "........", "........", "........", "........", "........", "R...K..R"};
    // The kings are in check here
    const Rows check{"r...k..r", "........", "........", "...QRQ..", "...qrq..", "........", "........", "R...K..R"};
    for (const Rows& position: { rows, check })
    {
      for (const bool is_white: { true, false })
      {
        const Color color{is_white ? Color::white : Color::black};
        const std::string row{is_white ? "1" : "8"};
        ChessGame short_side(position, color);
        do_moves(short_side, {"e" + row + "g" + row});
        QVERIFY(has_piece(short_side, "g" + row, color, PieceType::king));
        QVERIFY(has_piece(short_side, "f" + row, color, PieceType::rook));
        QVERIFY(!short_side.get_piece(to_square("e" + row)));
        QVERIFY(!short_side.get_piece(to_square("h" + row)));
        ChessGame long_side(position, color);
        do_moves(long_side, {"e" + row + "c" + row});
        QVERIFY(has_piece(long_side, "c" + row, color, PieceType::king));
        QVERIFY(has_piece(long_side, "d" + row, color, PieceType::rook));
        QVERIFY(!long_side.get_piece(to_square("e" + row)));
        QVERIFY(!long_side.get_piece(to_square("a" + row)));
      }
    }
    // Not when there is a piece in between
    QVERIFY(!can_move(ChessGame({"....k...", "........", "........", "........", "........", "........", "........", "RN..K.nR"}, Color::white), "e1c1"));
    QVERIFY(!can_move(ChessGame({"....k...", "........", "........", "........", "........", "........", "........", "RN..K.nR"}, Color::white), "e1g1"));
    // Not when the king has moved
    ChessGame king(rows, Color::white);
    do_moves(king, {"e1e2", "a8b8", "e2e1", "b8a8"});
    QVERIFY(!can_move(king, "e1g1"));
    QVERIFY(!can_move(king, "e1c1"));
    // Not with a rook that has moved, here the one of black at the a-file
    do_moves(king, {"e1e2"});
    QVERIFY(!can_move(king, "e8c8"));
    QVERIFY(can_move(king, "e8g8"));
    // Not with a rook of the other player
    ChessGame rook(rows, Color::black);
    do_moves(rook, {"h8h1"});
    QVERIFY(!can_move(rook, "e1g1"));
    QVERIFY(can_move(rook, "e1c1"));
  }

  /// Tests R3.7: A pawn can capture en passant as in chess. A pawn that can be captured en passant is visible to the pawn that can do so
  void pawn_can_capture_en_passant()
  {
    ChessGame white;
    do_moves(white, {"e2e4", "a7a6", "e4e5", "d7d5"});
    QVERIFY(is_in_sight(white, "d5"));
    ChessGame later{white};
    do_moves(white, {"e5d6"});
    QVERIFY(!white.get_piece(to_square("d5")));
    QVERIFY(has_piece(white, "d6", Color::white, PieceType::pawn));
    QVERIFY(white.get_captures() == std::vector<Piece>({{Color::black, PieceType::pawn}}));
    // Only directly after the pawn has moved two squares
    do_moves(later, {"h2h3", "h7h6"});
    QVERIFY(!can_move(later, "e5d6"));
    QVERIFY(!later.is_in_sight(to_square("d5")));
    ChessGame black;
    do_moves(black, {"a2a3", "e7e5", "a3a4", "e5e4", "f2f4"});
    QVERIFY(is_in_sight(black, "f4"));
    do_moves(black, {"e4f3"});
    QVERIFY(!black.get_piece(to_square("f4")));
    // Other pieces cannot be captured en passant
    ChessGame rook({"k.......", "...r....", "........", "....P...", "........", "........", "........", "K......."}, Color::black);
    do_moves(rook, {"d7d5"});
    QVERIFY(!can_move(rook, "e5d6"));
  }

  /// Tests R3.8: A pawn that reaches the other side of the board becomes a queen
  void pawn_becomes_a_queen()
  {
    ChessGame game({".n..k...", "P.......", "........", "........", "........", "........", ".......p", "....K.N."}, Color::white);
    do_moves(game, {"a7b8", "h2h1"});
    QVERIFY(has_piece(game, "b8", Color::white, PieceType::queen));
    QVERIFY(has_piece(game, "h1", Color::black, PieceType::queen));
  }

  /// Tests R3.9: When a player cannot do any move, the game is a draw
  void game_without_moves_is_a_draw()
  {
    ChessGame blocked({".......k", "........", "........", "........", "........", "p.......", "P.......", "........"}, Color::black);
    do_moves(blocked, {"h8h7"});
    QVERIFY(blocked.get_state() == State::draw);
    QVERIFY(!can_move(blocked, "a2a3"));
    QtChessWindow window;
    window.start(ChessGame({".......k", "........", "........", "........", "........", "p.......", "P.......", "........"}, Color::black));
    play(window, "h8h7");
    QVERIFY(window.get_text().contains("draw"));
  }

  /// Tests R4.1: Before each turn, the board is hidden, until the next player presses Enter or clicks. The text shows who is next and who must look away
  void board_is_hidden_before_each_turn()
  {
    QtChessWindow window;
    QVERIFY(window.get_page() == Page::next_turn);
    QVERIFY(window.get_text().contains("White is next"));
    QVERIFY(window.get_text().contains("Black: look away!"));
    const QImage hidden{window.grab().toImage()};
    QTest::keyClick(&window, Qt::Key_Return);
    QVERIFY(window.get_page() == Page::board);
    QVERIFY(window.get_text().isEmpty());
    QVERIFY(window.grab().toImage() != hidden);
    click(window, to_square("e2"));
    click(window, to_square("e4"));
    QVERIFY(window.get_page() == Page::next_turn);
    QVERIFY(window.get_text().contains("Black is next"));
    QVERIFY(window.get_text().contains("White: look away!"));
    // The board does not shine through: moving another piece looks the same
    QtChessWindow other;
    play(other, "a2a3");
    QCOMPARE(window.grab().toImage(), other.grab().toImage());
    click(window, {0, 0});
    QVERIFY(window.get_page() == Page::board);
  }

  /// Tests R4.2: Clicking twice to do a move does not start the turn of the other player
  void double_click_does_not_start_a_turn()
  {
    QtChessWindow window;
    play(window, "e2e4");
    QVERIFY(window.get_page() == Page::next_turn);
    QTest::mouseDClick(&window, Qt::LeftButton, Qt::NoModifier, QPoint(300, 300));
    // This is what is sent for the second click
    QtChessWindow second;
    play(second, "e2e4");
    QMouseEvent event(QEvent::MouseButtonDblClick, QPointF(300, 300), QPointF(300, 300), Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
    QCoreApplication::sendEvent(&second, &event);
    QVERIFY(second.get_page() == Page::next_turn);
  }

  /// Tests R4.3: The player whose turn it is has his/her pieces at the bottom
  void pieces_of_the_player_are_at_the_bottom()
  {
    QtChessWindow window;
    QCOMPARE(window.get_rect(to_square("a1")), QRectF(0, 560, 80, 80));
    QCOMPARE(window.get_rect(to_square("h8")), QRectF(560, 0, 80, 80));
    play(window, "e2e4");
    QCOMPARE(window.get_rect(to_square("a1")), QRectF(560, 0, 80, 80));
    QCOMPARE(window.get_rect(to_square("h8")), QRectF(0, 560, 80, 80));
  }

  /// Tests R4.4: A square in the fog shows a question mark
  void fog_shows_question_marks()
  {
    QtChessWindow window;
    QTest::keyClick(&window, Qt::Key_Return);
    for (const Square& square: get_all_squares())
    {
      const bool is_in_fog{get_color(window, square) == fog_color};
      QCOMPARE(is_in_fog, !window.get_game().is_in_sight(square));
      QCOMPARE(is_in_fog, square.y >= 4);
    }
    // Its picture is a question mark
    QCOMPARE(QImage(":/images/qm.png").convertToFormat(QImage::Format_RGB32).pixelColor(2, 2), fog_color);
  }

  /// Tests R4.5: A click, Space, Q or E selects a piece, or moves the selected piece. The selected piece has a blue outline and the squares it can move to are darker
  void piece_can_be_selected_and_moved()
  {
    for (const Qt::Key key: { Qt::Key_Space, Qt::Key_Q, Qt::Key_E })
    {
      QtChessWindow window;
      QTest::keyClick(&window, Qt::Key_Return);
      // There is no piece at the cursor
      QTest::keyClick(&window, key);
      QVERIFY(!window.get_selected());
      QTest::keyClick(&window, Qt::Key_Down);
      QTest::keyClick(&window, Qt::Key_Down);
      QTest::keyClick(&window, key);
      QVERIFY(window.get_selected() == to_square("d2"));
      QTest::keyClick(&window, Qt::Key_Up);
      QTest::keyClick(&window, key);
      QVERIFY(has_piece(window.get_game(), "d3", Color::white, PieceType::pawn));
    }
    QtChessWindow window;
    QTest::keyClick(&window, Qt::Key_Return);
    const QColor before{get_color(window, to_square("e4"))};
    const QColor other{get_color(window, to_square("d4"))};
    click(window, to_square("d2"));
    // Select another piece
    click(window, to_square("e2"));
    QVERIFY(window.get_selected() == to_square("e2"));
    QTest::keyClick(&window, Qt::Key_Left);
    QCOMPARE(get_outline(window, to_square("e2")), QColor(Qt::blue));
    QVERIFY(get_color(window, to_square("e4")).lightness() < before.lightness());
    // The piece that is not selected anymore cannot move
    QCOMPARE(get_color(window, to_square("d4")), other);
    // A move that cannot be done undoes the selection
    click(window, to_square("e5"));
    QVERIFY(!window.get_selected());
    QVERIFY(window.get_page() == Page::board);
  }

  /// Tests R4.6: The cursor is a red outline, that is moved with the arrow keys or with W, A, S and D
  void cursor_is_moved_with_the_keyboard()
  {
    for (const auto& keys: std::vector<std::vector<Qt::Key>>{
      {Qt::Key_Up, Qt::Key_Right, Qt::Key_Down, Qt::Key_Left}, {Qt::Key_W, Qt::Key_D, Qt::Key_S, Qt::Key_A}})
    {
      QtChessWindow window;
      QTest::keyClick(&window, Qt::Key_Return);
      for (const bool is_white: { true, false })
      {
        click(window, to_square("d5"));
        for (const auto& [key, expected]: std::vector<std::pair<Qt::Key, std::string>>{
          {keys[0], is_white ? "d6" : "d4"}, {keys[1], is_white ? "e6" : "c4"},
          {keys[2], is_white ? "e5" : "c5"}, {keys[3], "d5"}})
        {
          QTest::keyClick(&window, key);
          QVERIFY(window.get_cursor() == to_square(expected));
          QCOMPARE(get_outline(window, window.get_cursor()), QColor(Qt::red));
        }
        // The cursor stays at the board
        for (int i = 0; i != 9; ++i)
        {
          QTest::keyClick(&window, keys[2]);
          QTest::keyClick(&window, keys[3]);
        }
        QVERIFY(window.get_cursor() == to_square(is_white ? "a1" : "h8"));
        if (!is_white) continue;
        click(window, to_square("e2"));
        click(window, to_square("e4"));
        QTest::keyClick(&window, Qt::Key_Return);
      }
      // Holding a key moves the cursor once
      const Square cursor{window.get_cursor()};
      QKeyEvent event(QEvent::KeyPress, keys[0], Qt::NoModifier, "", true);
      QCoreApplication::sendEvent(&window, &event);
      QVERIFY(window.get_cursor() == cursor);
    }
  }

  /// Tests R4.7: After a move, the cursor is put at a random place, so that the other player does not know where it was
  void cursor_is_put_at_a_random_place()
  {
    std::set<std::pair<int, int>> places;
    for (int i = 0; i != 20; ++i)
    {
      QtChessWindow window;
      play(window, "e2e4");
      places.insert({window.get_cursor().x, window.get_cursor().y});
    }
    QVERIFY(places.size() > 5);
  }

  /// Tests R4.8: Pressing C shows or hides the coordinates of the squares
  void coordinates_can_be_shown()
  {
    QtChessWindow window;
    for (const bool is_white: { true, false })
    {
      QTest::keyClick(&window, Qt::Key_Return);
      // Is there a label at the left of this row and at the bottom of this column?
      const auto has_labels = [&](const Square& left, const Square& bottom)
      {
        const QImage image{window.grab().toImage()};
        const bool has_rank{image.pixelColor(window.get_rect(left).topLeft().toPoint() + QPoint(18, 1)) == Qt::black};
        const bool has_file{image.pixelColor(window.get_rect(bottom).bottomRight().toPoint() - QPoint(2, 2)) == Qt::black};
        return has_rank && has_file;
      };
      const auto has_all = [&]()
      {
        bool result{true};
        for (int i = 0; i != 8; ++i) result = result && has_labels({is_white ? 0 : 7, i}, {i, is_white ? 0 : 7});
        return result;
      };
      QVERIFY(!has_all());
      QTest::keyClick(&window, Qt::Key_C);
      QVERIFY(has_all());
      QTest::keyClick(&window, Qt::Key_C);
      QVERIFY(!has_all());
      if (!is_white) break;
      click(window, to_square("e2"));
      click(window, to_square("e4"));
    }
  }

  /// Tests R4.9: Pressing F removes the fog or brings it back, only for the player whose turn it is
  void fog_can_be_removed()
  {
    QtChessWindow window;
    const auto count_fog = [&]()
    {
      const std::vector<Square> squares{get_all_squares()};
      return std::count_if(squares.begin(), squares.end(), [&](const Square& s) { return get_color(window, s) == fog_color; });
    };
    QTest::keyClick(&window, Qt::Key_Return);
    QVERIFY(count_fog() > 0);
    QTest::keyClick(&window, Qt::Key_F);
    QCOMPARE(count_fog(), 0);
    click(window, to_square("e2"));
    click(window, to_square("e4"));
    QTest::keyClick(&window, Qt::Key_Return);
    QVERIFY(count_fog() > 0);
    click(window, to_square("e7"));
    click(window, to_square("e5"));
    QTest::keyClick(&window, Qt::Key_Return);
    QCOMPARE(count_fog(), 0);
    QTest::keyClick(&window, Qt::Key_F);
    QVERIFY(count_fog() > 0);
  }

  /// Tests R4.10: Pressing P shows or hides the captured pieces
  void captured_pieces_can_be_shown()
  {
    QtChessWindow window;
    for (const std::string move: { "e2e4", "d7d5", "e4d5", "d8d5" }) play(window, move);
    QTest::keyClick(&window, Qt::Key_Return);
    QVERIFY(window.get_game().get_captures() == std::vector<Piece>({{Color::black, PieceType::pawn}, {Color::white, PieceType::pawn}}));
    // Each captured piece is 40 x 40 pixels, white ones are at the top
    const QColor background(128, 128, 128);
    const auto has_piece_at = [&](const int column, const int row)
    {
      const QImage image{window.grab().toImage().copy(column * 40, 280 + (row * 40), 40, 40)};
      return image.pixelColor(1, 1) == background && image.pixelColor(20, 25) != background;
    };
    QVERIFY(!has_piece_at(0, 0));
    QTest::keyClick(&window, Qt::Key_P);
    QVERIFY(has_piece_at(0, 0));
    QVERIFY(has_piece_at(0, 1));
    QVERIFY(!has_piece_at(1, 0));
    QVERIFY(!has_piece_at(1, 1));
    QTest::keyClick(&window, Qt::Key_P);
    QVERIFY(!has_piece_at(0, 0));
  }

  /// Tests R4.11: At the end, the whole board and the winner are shown. Then, Enter or a click starts a new game
  void winner_is_shown()
  {
    for (const bool is_white: { true, false })
    {
      QtChessWindow window;
      window.start(ChessGame({"k....R..", "........", "........", "........", "........", "........", "........", "K.r....."}, is_white ? Color::white : Color::black));
      play(window, is_white ? "f8a8" : "c1a1");
      QVERIFY(window.get_page() == Page::game_over);
      QVERIFY(window.get_text().contains(is_white ? "White has won!" : "Black has won!"));
      for (const Square& square: get_all_squares()) QVERIFY(get_color(window, square) != fog_color);
      if (is_white) click(window, {0, 0});
      else QTest::keyClick(&window, Qt::Key_Return);
      QVERIFY(window.get_page() == Page::next_turn);
      QVERIFY(has_piece(window.get_game(), "e1", Color::white, PieceType::king));
    }
  }

  /// Tests R4.12: The board is square and scales to the size of the window
  void board_scales_to_the_window()
  {
    QtChessWindow window;
    QCOMPARE(window.size(), QSize(640, 640));
    for (const QSize& size: { QSize(400, 400), QSize(800, 500), QSize(300, 700) })
    {
      window.resize(size);
      const QRectF board{window.get_rect(to_square("a8")).united(window.get_rect(to_square("h1")))};
      QCOMPARE(board.width(), 1.0 * std::min(size.width(), size.height()));
      QCOMPARE(board.height(), board.width());
      QCOMPARE(board.center(), QRectF(QPointF(0, 0), size).center());
    }
  }

  /// Tests R5.1: The code is at <https://github.com/richelbilderbeek/SearchAndDestroyChess>
  void code_is_on_github()
  {
    QVERIFY(read("zensical.toml").contains("repo_url = \"https://github.com/richelbilderbeek/SearchAndDestroyChess\""));
  }

  /// Tests R5.2: Written in C++17
  void code_is_cpp17()
  {
    QCOMPARE(__cplusplus / 100, 2017L);
  }

  /// Tests R5.3: The game uses Qt 6
  void game_uses_qt6()
  {
    QCOMPARE(QT_VERSION_MAJOR, 6);
    QVERIFY(read("SearchAndDestroyChess.pro").contains("lessThan(QT_MAJOR_VERSION, 6): error"));
  }

  /// Tests R5.4: The game is free software, with the GPL 3.0 license
  void license_is_gpl3()
  {
    QVERIFY(read("LICENSE").contains("GNU GENERAL PUBLIC LICENSE"));
    QVERIFY(read("LICENSE").contains("Version 3"));
  }

  /// Tests R5.5: SearchAndDestroyChess has a 100% code coverage
  void code_coverage_is_complete()
  {
    // No line of the code is excluded from being measured
    QDir folder{QDir::current()};
    while (!folder.exists("docs/requirements.md")) QVERIFY(folder.cdUp());
    for (const QString& filename: folder.entryList({"*.cpp", "*.h"}))
    {
      if (filename.endsWith("_test.cpp")) continue;
      QVERIFY2(!read(filename).contains("_EXCL_"), qPrintable(filename));
      QVERIFY2(!read(".github/workflows/check_build.yaml").contains(filename), qPrintable(filename));
    }
    const QString script{read(".github/workflows/check_build.yaml")};
    for (const QString text: { "--fail-under-line 100", "--fail-under-branch 100", "start_and_close_game.sh" })
    {
      QVERIFY2(script.contains(text), qPrintable(text));
    }
  }

  /// Tests R5.6: The proof of a requirement that is tested by code is a direct link to its test
  void requirements_link_to_their_test()
  {
    const auto tests = find_requirement_tests();
    for (const requirement& r: read_requirements())
    {
      if (r.status != "Done" || untestable_requirements.count(r.id)) continue;
      const auto test = tests.find(r.id);
      QVERIFY2(test != tests.end(), qPrintable(r.id));
      // If this fails, run 'scripts/update_requirements_proof.py'
      QVERIFY2(r.proof.contains("/blob/main/" + test->second + ")"), qPrintable(r.id));
    }
  }

  /// Tests R6.1: The game is cross-platform: it runs on Linux and Windows
  void game_runs_on_linux_and_windows()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_desktop:"));
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_windows:"));
  }

  /// Tests R6.2: The Windows version can be downloaded and runs without installing Qt
  void windows_version_is_self_contained()
  {
    QVERIFY(read("docs/README.md").contains("searchanddestroychess_windows.zip"));
    QVERIFY(read(".github/workflows/build_game.yaml").contains("keep running without Qt being installed"));
  }

  /// Tests R6.3: The game can be played in a web browser
  void game_can_be_played_in_a_browser()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_wasm:"));
    QVERIFY(read("docs/play.md").contains("<iframe src=\"game/searchanddestroychess.html\""));
  }

  /// Tests R6.4: The game can be played on itch.io
  void game_is_on_itch()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.itch.io/searchanddestroychess"));
  }

  /// Tests R6.5: Every change to the game is uploaded to itch.io automatically
  void game_is_uploaded_to_itch()
  {
    QVERIFY(read(".github/workflows/release_itch.yaml").contains("workflow_run:"));
    QVERIFY(read(".github/workflows/release_itch.yaml").contains("butler push"));
  }

  /// Tests R6.6: The game can be downloaded as a Debian package
  void game_is_a_debian_package()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.github.io/SearchAndDestroyChess/searchanddestroychess.deb"));
    QVERIFY(read("debian/control").contains("Package: searchanddestroychess"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("name: searchanddestroychess_debian"));
  }

  /// Tests R7.1: A CI script checks that the game builds and that its tests pass
  void ci_builds_and_tests()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("qmake6 SearchAndDestroyChess.pro"));
    QVERIFY(read(".github/workflows/check_build.yaml").contains("./searchanddestroychess_test"));
  }

  /// Tests R7.2: A CI script checks that the code coverage is 100%
  void ci_checks_coverage()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("Measure code coverage, fail if below 100%"));
  }

  /// Tests R7.3: A CI script checks that the desktop versions start and keep running
  void ci_starts_the_desktop_versions()
  {
    QCOMPARE(read(".github/workflows/build_game.yaml").count("The game must start and keep running"), 2);
  }

  /// Tests R7.4: A CI script checks that the browser version works, by playing it in a browser
  void ci_plays_the_browser_version()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("python scripts/test_play_page.py"));
  }

  /// Tests R7.5: A CI script checks the style of all Markdown files
  void ci_checks_markdown()
  {
    QVERIFY(read(".github/workflows/check_markdown.yaml").contains("markdownlint"));
  }

  /// Tests R7.6: A CI script checks the spelling of all Markdown files
  void ci_checks_spelling()
  {
    QVERIFY(read(".github/workflows/check_spelling.yaml").contains("pyspelling"));
  }

  /// Tests R7.7: A CI script checks for broken links
  void ci_checks_links()
  {
    QVERIFY(read(".github/workflows/check_links.yaml").contains("link-check"));
  }

  /// Tests R7.8: A CI script checks that the Debian package installs, runs and uninstalls
  void ci_checks_the_debian_package()
  {
    const QString script{read(".github/workflows/build_game.yaml")};
    for (const QString text: { "\"debian:13\"", "\"ubuntu:24.04\"", "The package must install",
      "The installed game must run on a screen", "The package must uninstall" })
    {
      QVERIFY2(script.contains(text), qPrintable(text));
    }
  }

  /// Tests R7.9: The game's code coverage is displayed as a badge in the root `README.md` file
  void readme_shows_code_coverage_badge()
  {
    const QString readme{read("README.md")};
    QVERIFY(readme.contains("codecov.io/gh/richelbilderbeek/"));
    QVERIFY(readme.contains("badge.svg"));
  }

  /// Tests R8.1: There is a Zensical website about the game, that is updated by a CI script
  void website_is_updated_by_ci()
  {
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("zensical build"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("actions/deploy-pages"));
  }

  /// Tests R8.2: The 'Play' page has the game, playable in the browser
  void play_page_has_the_game()
  {
    QVERIFY(read("zensical.toml").contains("\"play.md\""));
    QVERIFY(read("docs/play.md").contains("<iframe"));
  }

  /// Tests R8.3: The 'Devlog' page has the posts of the devlog on itch.io, newest first
  void devlog_is_newest_first()
  {
    const QStringList dates{find_all(read("docs/devlog.md"), R"(^(\d{4}-\d{2}-\d{2})\. )")};
    QVERIFY(!dates.isEmpty());
    QVERIFY(std::is_sorted(dates.rbegin(), dates.rend()));
  }

  /// Tests R8.4: The visitors of each page are counted with GoatCounter, without using cookies
  void visitors_are_counted()
  {
    QVERIFY(read("zensical.toml").contains("javascripts/goatcounter.js"));
    QVERIFY(read("docs/javascripts/goatcounter.js").contains("goatcounter.com"));
  }

  /// Tests R8.5: The 'Screenshots' page shows screenshots of new features in later releases
  void screenshots_page_shows_new_features()
  {
    QVERIFY(read("zensical.toml").contains("{ \"Screenshots\" = \"screenshots.md\" }"));
    const QString page{read("docs/screenshots.md")};
    const QStringList versions{find_all(page, R"(^## (Next version|Version \d+\.\d+)$)")};
    QVERIFY(versions.size() > 1);
    // Each version says what is new and shows it
    for (const QString& section: page.split("\n## ").mid(1))
    {
      QVERIFY2(section.contains("\nNew: "), qPrintable(section));
      const QStringList pictures{find_all(section, R"(!\[[^\]]+\]\(([^)]+)\))")};
      QVERIFY2(!pictures.isEmpty(), qPrintable(section));
      for (const QString& picture: pictures) QVERIFY(!read_bytes("docs/" + picture).isEmpty());
    }
  }

  /// Tests R8.6: The website matches the theme of the game and uses in-game sprites
  void website_uses_in_game_sprites()
  {
    QVERIFY(read("zensical.toml").contains("\"stylesheets/searchanddestroychess.css\""));
    const QString style{read("docs/stylesheets/searchanddestroychess.css")};
    for (const QString sprite: { "d.png", "l.png", "qm.png" })
    {
      QVERIFY2(style.contains("../" + sprite), qPrintable(sprite));
      QVERIFY2(read_bytes("docs/" + sprite) == read_bytes("Sprites/" + sprite), qPrintable(sprite));
    }
    // The color of the fog
    QVERIFY(style.contains("rgb(204 204 204)"));
  }
};

QTEST_MAIN(searchanddestroychess_test)
#include "searchanddestroychess_test.moc"
