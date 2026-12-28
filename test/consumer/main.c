/*          Copyright Rein Halbersma 2026.
   Distributed under the Boost Software License, Version 1.0.
      (See accompanying file LICENSE_1_0.txt or copy at
            http://www.boost.org/LICENSE_1_0.txt) */

#include <ludi/dref.h> /* dref_create, dref_destroy, dref_find_variant, dref_num_moves */

/* A program in C, which the interface has to be for. */
int main(void)
{
        dref_game* const game = dref_create(dref_find_variant("international"));
        int const num_moves = game != 0 ? dref_num_moves(game) : 0;
        dref_destroy(game);
        return num_moves == 9 ? 0 : 1;
}
