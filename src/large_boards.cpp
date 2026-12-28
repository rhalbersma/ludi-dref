//          Copyright Rein Halbersma 2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include "basic_game.hpp"        // make_entry
#include "game.hpp"              // entry
#include <ludi/dctl/ui/hub.hpp>  // frisian
#include <ludi/dctl/variant.hpp> // breakthrough, giveaway, international, killer
#include <array>                 // array
#include <span>                  // span

// The games of Hub, on 100 squares. Its Frisian ends at the third repetition.
auto large_boards()
        -> std::span<entry const>
{
        namespace variants            = dctl::variants;
        static constexpr auto entries = std::array{
                make_entry<variants::international>("international", "normal"),
                make_entry<variants::killer>("killer", "killer"),
                make_entry<variants::breakthrough>("breakthrough", "bt"),
                make_entry<dctl::hub::games::frisian::variant>("frisian", "frisian"),
                make_entry<variants::giveaway>("losing", "losing"),
        };
        return entries;
}
