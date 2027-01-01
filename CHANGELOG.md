# Changelog

## 0.2.0 (2027-01-01)

- `dref_perft` counts the lines of moves from a position, and [a page on the site](doc/perft.md) runs it in the browser.
- A release carries the shared library, ready to use, for Windows (x64 and x86), Linux (x64) and macOS (arm64).
- Run CI on cpp-ci v0.29.0.

## 0.1.0 (2026-12-28)

- A shared library with a plain C interface, `<ludi/dref.h>`, that referees fifteen draughts and checkers variants by
  the rules of ludi-dctl: the legal moves of a position in the notation of Hub and in that of PDN, the position as a
  FEN and as Hub sends it, and when a game is over, who won it, and by which rule.
