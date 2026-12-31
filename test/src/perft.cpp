//          Copyright Rein Halbersma 2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dref.h>              // dref_*
#include <test/game.hpp>            // create
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK_EQUAL, BOOST_REQUIRE, BOOST_TEST_CONTEXT
#include <array>                    // array
#include <ranges>                   // iota

namespace {

[[nodiscard]] auto perft(test::game const& g, int depth, int every_order = 0)
        -> long long
{
        auto sum = 0LL;
        for (auto const move : std::views::iota(0, dref_num_moves(g.get()))) {
                sum += dref_perft(g.get(), move, depth, every_order);
        }
        return sum;
}

} // namespace

BOOST_AUTO_TEST_SUITE(Perft)

// As published on the forums that Ludi-dctl's tests name, where all counts of these and of longer lines are.
BOOST_AUTO_TEST_CASE(TheStartOfEachGameHasThePublishedCounts)
{
        struct published
        {
                char const* variant;
                int depth;
                long long count;
        };

        for (auto const& p : std::array{
                     published{.variant = "international", .depth = 6, .count = 167'140},
                     published{.variant = "killer", .depth = 6, .count = 167'140},
                     published{.variant = "frisian", .depth = 6, .count = 102'431},
                     published{.variant = "checkers", .depth = 7, .count = 179'740},
                     published{.variant = "italian", .depth = 7, .count = 177'532},
                     published{.variant = "pool", .depth = 7, .count = 190'146},
                     published{.variant = "spanish", .depth = 7, .count = 177'532},
                     published{.variant = "russian", .depth = 7, .count = 190'146},
                     published{.variant = "brazilian", .depth = 7, .count = 187'302},
                     published{.variant = "czech", .depth = 7, .count = 179'740},
             }) {
                BOOST_TEST_CONTEXT(p.variant)
                {
                        auto const g = test::create(p.variant);
                        BOOST_REQUIRE(g != nullptr);
                        BOOST_CHECK_EQUAL(perft(g, p.depth), p.count);
                }
        }
}

BOOST_AUTO_TEST_CASE(ItGoesOnFromEachMove)
{
        auto const g = test::create("international", "B:BK17,K24:W6,9,10,11,20,21,22,23,30,K31,33,37,41,42,43,44,46");
        BOOST_REQUIRE(g != nullptr);
        BOOST_CHECK_EQUAL(perft(g, 1), 14);
        BOOST_CHECK_EQUAL(perft(g, 4), 5'432);
        auto const count = dref_perft(g.get(), 3, 4, 0);
        BOOST_REQUIRE(dref_make(g.get(), 3) == 1);
        BOOST_CHECK_EQUAL(perft(g, 3), count);
}

// The man goes round, in either direction.
BOOST_AUTO_TEST_CASE(EachOrderOfACaptureCountsWhenAsked)
{
        auto const g = test::create("international", "W:W28:B12,13,22,23");
        BOOST_REQUIRE(g != nullptr);
        BOOST_CHECK_EQUAL(dref_num_moves(g.get()), 1);
        BOOST_CHECK_EQUAL(perft(g, 1, 0), 1);
        BOOST_CHECK_EQUAL(perft(g, 1, 1), 2);
}

BOOST_AUTO_TEST_CASE(NoMoveAndNoDepthHaveNoCount)
{
        auto const g = test::create("checkers");
        BOOST_CHECK_EQUAL(dref_perft(g.get(), -1, 1, 0), -1);
        BOOST_CHECK_EQUAL(dref_perft(g.get(), dref_num_moves(g.get()), 1, 0), -1);
        BOOST_CHECK_EQUAL(dref_perft(g.get(), 0, 0, 0), -1);
}

BOOST_AUTO_TEST_SUITE_END()
