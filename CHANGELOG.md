# Changelog

## 0.3.0 (2027-01-01)

- `dref` is the referee as a program, which answers questions in text on standard input and output:
  [its protocol](doc/referee.md) has nothing of draughts in it, so that a tournament manager can use it for any game.
- A variant has the name of its rules, and then that of its goal if it is not the usual one: `checkers`,
  `checkers-giveaway`, `checkers-breakthrough`. Every variant has all three now.
- Frysk! is new, as `frysk`. With it there are 36 variants in place of 15.
- `breakthrough`, `losing`, `suicidecheckers` and `kingscourt` have a new name, and `dref_find_variant` still finds them
  by the old one, as it does by their name in Hub. `dref_variant_alias` has such another name.
- A release carries the program, ready to use, beside the library.
- The tests are built for `x86-64-v3` on x86-64. The library and the program still run on any x86-64 processor.

## 0.2.0 (2027-01-01)

- `dref_perft` counts the lines of moves from a position, and [a page on the site](doc/perft.md) runs it in the browser.
- A release carries the shared library, ready to use, for Windows (x64 and x86), Linux (x64) and macOS (arm64).
- Run CI on cpp-ci v0.29.0.

## 0.1.0 (2026-12-28)

- A shared library with a plain C interface, `<ludi/dref.h>`, that referees fifteen draughts and checkers variants by
  the rules of ludi-dctl: the legal moves of a position in the notation of Hub and in that of PDN, the position as a
  FEN and as Hub sends it, and when a game is over, who won it, and by which rule.
