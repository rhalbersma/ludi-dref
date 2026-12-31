# Changelog

## 0.1.0 (unreleased)

- A shared library with a plain C interface, `<ludi/dref.h>`, that referees fifteen draughts and checkers variants by
  the rules of ludi-dctl: the legal moves of a position in the notation of Hub and in that of PDN, the position as a
  FEN and as Hub sends it, and when a game is over, who won it, and by which rule.
- `dref_perft` counts the lines of moves from a position, and [a page on the site](doc/perft.md) runs it in the browser.
