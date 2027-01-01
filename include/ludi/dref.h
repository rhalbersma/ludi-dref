//          Copyright Rein Halbersma 2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DREF_H
#define LUDI_DREF_H

// A referee for draughts and checkers: the rules of each variant, the moves of a position, and the end of a game.
//
// The interface is plain C, so that a program in any language can load the library at run time. It holds no state but that of
// the games that a caller creates. Any number of threads may each play games of their own; two of them may not use one game at
// the same time. No C++ exception comes out of it.
//
// A function that writes a text takes a buffer and its size in bytes, and returns the length of the whole text without the
// final zero. When that is not smaller than the size, the text was cut short, as snprintf does it: a null buffer of size 0
// asks for the length alone. A function that fails returns what its comment says, and then changes nothing.

#if defined(LUDI_DREF_STATIC)
#define LUDI_DREF_API
#elif defined(_WIN32)
#if defined(LUDI_DREF_BUILD)
#define LUDI_DREF_API __declspec(dllexport)
#else
#define LUDI_DREF_API __declspec(dllimport)
#endif
#else
#define LUDI_DREF_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

// The number of this interface. It grows when a program that was built for an older one no longer works, and then only.
#define DREF_INTERFACE 1

LUDI_DREF_API int dref_interface(void);
// The version of the library, such as "0.3.0".
LUDI_DREF_API char const* dref_version(void);

// The variants, numbered from 0. The functions below return a null pointer, 0 or -1 for a number that has none.

LUDI_DREF_API int dref_num_variants(void);
// A name for each of them: "international", "international-giveaway", "international-breakthrough", and so on for the other
// variants. The numbers may change between versions, but the names stay.
LUDI_DREF_API char const* dref_variant_name(int variant);
// Another name for it, such as "suicidecheckers" for "checkers-giveaway", or a null pointer.
LUDI_DREF_API char const* dref_variant_alias(int variant);
// The number that has this name, alias or name in Hub, or -1.
LUDI_DREF_API int dref_find_variant(char const* name);
// What an engine that speaks Hub calls it, such as "normal".
LUDI_DREF_API char const* dref_hub_name(int variant);
// The GameType tag of a game in PDN, such as "20,W,10,10,N2,0", which is empty where the standard has none.
// The length of the text, or -1.
LUDI_DREF_API int dref_game_type(int variant, char* text, int size);
LUDI_DREF_API int dref_width(int variant);
LUDI_DREF_API int dref_height(int variant);
// The squares have the numbers of the rules, from 1 to this one.
LUDI_DREF_API int dref_num_squares(int variant);
// Where a square is, with the men of white at the bottom: its column from the left and its row from the bottom, both from 0.
// Returns 1, or 0 if there is no such square.
LUDI_DREF_API int dref_locate(int variant, int square, int* column, int* row);

// A game: the position on the board, and those before it.

typedef struct dref_game dref_game;

// A new game at the start of a variant, or a null pointer.
LUDI_DREF_API dref_game* dref_create(int variant);
// A copy with the whole game so far, or a null pointer.
LUDI_DREF_API dref_game* dref_clone(dref_game const* game);
// Does nothing with a null pointer.
LUDI_DREF_API void dref_destroy(dref_game const* game);

LUDI_DREF_API int dref_variant(dref_game const* game);
// Starts again from a position such as "W:W31-50:B1-20". Returns 1, or 0 if it is not a legal one.
LUDI_DREF_API int dref_set_fen(dref_game* game, char const* fen);
// The length of the text, or -1.
LUDI_DREF_API int dref_fen(dref_game const* game, char* text, int size);
// The side to move, W or B, and then a letter for each square: w and b for men, W and B for kings, e where it is empty. The
// length of the text, or -1.
LUDI_DREF_API int dref_squares(dref_game const* game, char* text, int size);
// What follows "pos" in the command of Hub: a position, and the moves since then that a repetition may go back to. The length
// of the text, or -1.
LUDI_DREF_API int dref_hub_position(dref_game const* game, char* text, int size);

// The legal moves of the side to move, numbered from 0. There are none left when a game ends that way.

enum dref_notation
{
        DREF_HUB, // squares by their numbers, with all that a capture takes: 28x19x23
        DREF_PDN  // as short as is clear, and in the squares that the rules of the variant have: 28x19 or c3-d4
};

LUDI_DREF_API int dref_num_moves(dref_game const* game);
// The square that a move leaves and the one it goes to, or 0.
LUDI_DREF_API int dref_move_from(dref_game const* game, int move);
LUDI_DREF_API int dref_move_to(dref_game const* game, int move);
// The length of the text, or -1.
LUDI_DREF_API int dref_move_text(dref_game const* game, int move, int notation, char* text, int size);
// The number of the move that a text in either notation stands for, or -1 if there is none, or more than one.
LUDI_DREF_API int dref_find_move(dref_game const* game, char const* text);
// Makes a move. Returns 1, or 0 if there is no such move.
LUDI_DREF_API int dref_make(dref_game* game, int move);
// Takes back the last move. Returns 1, or 0 at the start.
LUDI_DREF_API int dref_undo(dref_game* game);
// Perft: the number of lines of exactly this many moves that start with this one, to compare with another program's. Its sum
// over the moves is the perft of the position. A side without moves ends a line early, but a draw does not. Captures that
// take the same pieces to the same square are one move, unless every_order is not 0: then each order counts. Each move more
// takes several times as long. Returns -1 for a move that is not there, or a depth below 1.
LUDI_DREF_API long long dref_perft(dref_game const* game, int move, int depth, int every_order);

enum dref_verdict
{
        DREF_ONGOING,
        DREF_WHITE_WINS,
        DREF_BLACK_WINS,
        DREF_DRAW
};

// Whether the rules end the game here, and how. The reason is a short text, such as "no moves left" or "3-fold repetition",
// and empty for a game that goes on; pass a null buffer of size 0 to leave it. Returns one of the above, or -1.
LUDI_DREF_API int dref_judge(dref_game const* game, char* reason, int size);

#ifdef __cplusplus
} // extern "C"
#endif

#endif // LUDI_DREF_H
