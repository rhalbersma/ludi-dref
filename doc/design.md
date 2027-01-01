# Design

## Why a library of its own

A tournament manager such as Cute Chess is a C++11 or C++17 program that people build with the compiler they have. The
rules of draughts are in ludi-dctl, whose headers need C++23 and Boost. A shared library with a C interface keeps the
two apart: the program loads one file at run time, and is built as it always was. It works without that file too, for
the games that it knows itself.

## The interface

- **Plain C.** No C++ type, exception or allocation is seen by a caller. Any language that can call C can use it.
- **A handle for each game.** The library has no state of its own, and starts no thread. A program may play as many
  games at once as it likes, each in a thread of its own.
- **Texts go into the buffer of the caller**, as `snprintf` writes them, so neither side frees what the other
  allocated. On Windows the two may have different runtimes.
- **Moves are numbers.** A caller makes a move by its place among the legal ones. A text from an engine becomes such a
  number, or -1 when it is not a legal move.
- **Squares have the numbers of the rules**, and `dref_locate` says where each one is. A caller that draws a board, or
  has squares of its own, needs to know nothing else of how a variant numbers them.
- **One interface number.** `DREF_INTERFACE` grows only when a program that was built for an older one no longer works.
  A new variant or function leaves it as it is.

## The program

The library spares a tournament manager the rules, but it still has to load a file, find its functions and call them,
and the C interface speaks of squares and of Hub. `dref` is a process instead, as an engine is, and its
[protocol](referee.md) is text that fits any game.

- **Each question has the whole game in it**, as `position` has in UCI. So there is no state to keep in step, and one
  process can serve many games. An answer takes some 0.1 ms, which is nothing beside a move.
- **Each answer says when it ends**, so a caller never waits for what does not come.
- **One file.** The library is compiled into it, and with `LUDI_DREF_STATIC_RUNTIME` the C++ runtime is too.

It uses only the C interface of the library, in `src/referee.hpp`.

## The implementation

`game` is the abstract game that the C functions call, and `basic_game` implements it once, as a template over the
variants of ludi-dctl. Each variant is thus one line in a table, and the
variants that differ in their goal alone share their moves. The tables are in three files, as each variant takes
the compiler a while, and those can be compiled at the same time.

Nothing that is thrown leaves a C function: each returns what its comment says for a failure, and the game is then as it
was before.
