//          Copyright Rein Halbersma 2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include "basic_game.hpp"        // make_entry
#include "game.hpp"              // entry
#include <ludi/dctl/variant.hpp> // brazilian, czech, russian, thai
#include <array>                 // array
#include <span>                  // span

// The games on 64 squares whose rules name them as in chess, and Thai, which has no rulebook that says.
auto lettered_boards()
        -> std::span<entry const>
{
        namespace variants            = dctl::variants;
        static constexpr auto entries = std::array{
                make_entry<variants::russian>("russian", "russian"),
                make_entry<variants::brazilian>("brazilian", "brazilian"),
                make_entry<variants::czech>("czech", "czech"),
                make_entry<variants::thai>("thai", "thai"),
        };
        return entries;
}
