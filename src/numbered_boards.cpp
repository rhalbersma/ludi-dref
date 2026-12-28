//          Copyright Rein Halbersma 2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include "basic_game.hpp"        // make_entry
#include "game.hpp"              // entry
#include <ludi/dctl/variant.hpp> // checkers, italian, kingscourt, pool, spanish, suicide
#include <array>                 // array
#include <span>                  // span

// The games on 64 squares whose rules number them.
auto numbered_boards()
        -> std::span<entry const>
{
        namespace variants            = dctl::variants;
        static constexpr auto entries = std::array{
                make_entry<variants::checkers>("checkers", "checkers"),
                make_entry<variants::suicide>("suicidecheckers", "suicide"),
                make_entry<variants::kingscourt>("kingscourt", "kingscourt"),
                make_entry<variants::italian>("italian", "italian"),
                make_entry<variants::pool>("pool", "pool"),
                make_entry<variants::spanish>("spanish", "spanish"),
        };
        return entries;
}
