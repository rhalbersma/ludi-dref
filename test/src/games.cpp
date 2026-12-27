//          Copyright Rein Halbersma 2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dref.h>              // dref_*
#include <test/game.hpp>            // fen, game, hub_position, move, reason, squares
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL, BOOST_REQUIRE, BOOST_TEST_CONTEXT
#include <cstddef>                  // size_t
#include <random>                   // minstd_rand
#include <set>                      // set
#include <string>                   // string
#include <utility>                  // pair
#include <vector>                   // vector

BOOST_AUTO_TEST_SUITE(Games)

// Plays games at random, and checks at each position what a program that referees a game relies on.
BOOST_AUTO_TEST_CASE(EveryVariantGoesFromStartToEndAndBack) // NOLINT(readability-function-cognitive-complexity): the macros of the checks
{
        auto random = std::minstd_rand(1); // NOLINT(cert-msc32-c,cert-msc51-cpp,bugprone-random-generator-seed): the same games every run
        for (auto v = 0; v < dref_num_variants(); ++v) {
                BOOST_TEST_CONTEXT(dref_variant_name(v))
                {
                        for (auto n = 0; n < 5; ++n) {
                                auto const g  = test::game(dref_create(v));
                                auto const at = [&] -> std::pair<std::string, std::string> { return {test::fen(g), test::hub_position(g)}; };
                                auto before   = std::vector<std::pair<std::string, std::string>>();
                                while (dref_judge(g.get(), nullptr, 0) == DREF_ONGOING) {
                                        BOOST_CHECK_EQUAL(test::reason(g), "");
                                        auto const num_moves = dref_num_moves(g.get());
                                        BOOST_REQUIRE(num_moves > 0);
                                        auto texts = std::set<std::string>();
                                        for (auto m = 0; m < num_moves; ++m) {
                                                auto const hub = test::move(g, m, DREF_HUB);
                                                BOOST_CHECK(texts.insert(hub).second);
                                                BOOST_CHECK_EQUAL(dref_find_move(g.get(), hub.c_str()), m);
                                                BOOST_CHECK_EQUAL(dref_find_move(g.get(), test::move(g, m, DREF_PDN).c_str()), m);
                                                auto const side = test::squares(g);
                                                auto const from = static_cast<std::size_t>(dref_move_from(g.get(), m));
                                                BOOST_REQUIRE(from < side.size());
                                                BOOST_CHECK((side[0] == 'W') == (side[from] == 'w' or side[from] == 'W'));
                                                BOOST_CHECK(1 <= dref_move_to(g.get(), m) and dref_move_to(g.get(), m) <= dref_num_squares(v));
                                        }
                                        // Somebody else reads the same position from its text.
                                        auto const other = test::game(dref_create(v));
                                        BOOST_REQUIRE(dref_set_fen(other.get(), test::fen(g).c_str()) == 1);
                                        BOOST_CHECK_EQUAL(test::squares(other), test::squares(g));
                                        BOOST_CHECK_EQUAL(dref_num_moves(other.get()), num_moves);

                                        before.push_back(at());
                                        BOOST_REQUIRE(dref_make(g.get(), static_cast<int>(random() % static_cast<unsigned>(num_moves))) == 1);
                                }
                                BOOST_CHECK(not test::reason(g).empty());
                                while (not before.empty()) {
                                        BOOST_REQUIRE(dref_undo(g.get()) == 1);
                                        BOOST_CHECK(at() == before.back());
                                        before.pop_back();
                                }
                                BOOST_CHECK_EQUAL(dref_undo(g.get()), 0);
                        }
                }
        }
}

BOOST_AUTO_TEST_SUITE_END()
