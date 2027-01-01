//          Copyright Rein Halbersma 2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/dref.h>              // dref_*
#include <test/game.hpp>            // create, fen, game, move, play, text_of
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL, BOOST_REQUIRE, BOOST_TEST_CONTEXT
#include <array>                    // array
#include <cstddef>                  // size_t
#include <string>                   // string
#include <string_view>              // string_view
#include <utility>                  // cmp_less
#include <vector>                   // vector

BOOST_AUTO_TEST_SUITE(Interface)

BOOST_AUTO_TEST_CASE(ItSaysWhichOneItIs)
{
        BOOST_CHECK_EQUAL(dref_interface(), DREF_INTERFACE);
        BOOST_CHECK_EQUAL(dref_version(), "0.3.0");
}

BOOST_AUTO_TEST_CASE(EveryVariantIsFoundByItsName)
{
        BOOST_CHECK_EQUAL(dref_num_variants(), 36);
        for (auto v = 0; v < dref_num_variants(); ++v) {
                BOOST_CHECK_EQUAL(dref_find_variant(dref_variant_name(v)), v);
        }
        BOOST_CHECK_EQUAL(dref_find_variant("chess"), -1);
        BOOST_CHECK_EQUAL(dref_find_variant("chess-giveaway"), -1);
        BOOST_CHECK_EQUAL(dref_find_variant(nullptr), -1);
}

BOOST_AUTO_TEST_CASE(EveryVariantHasThreeGoals)
{
        for (auto v = 0; v < dref_num_variants(); v += 3) {
                auto const name = std::string(dref_variant_name(v));
                BOOST_CHECK(not name.contains('-'));
                BOOST_CHECK_EQUAL(dref_variant_name(v + 1), name + "-giveaway");
                BOOST_CHECK_EQUAL(dref_variant_name(v + 2), name + "-breakthrough");
        }
}

BOOST_AUTO_TEST_CASE(AVariantIsFoundByItsOtherNamesToo)
{
        auto const found = [](char const* name) -> char const* { return dref_variant_name(dref_find_variant(name)); };
        BOOST_CHECK_EQUAL(found("normal"), "international");
        BOOST_CHECK_EQUAL(found("losing"), "international-giveaway");
        BOOST_CHECK_EQUAL(found("bt"), "international-breakthrough");
        BOOST_CHECK_EQUAL(found("breakthrough"), "international-breakthrough");
        BOOST_CHECK_EQUAL(found("suicide"), "checkers-giveaway");
        BOOST_CHECK_EQUAL(found("suicidecheckers"), "checkers-giveaway");
        BOOST_CHECK_EQUAL(found("kingscourt"), "checkers-breakthrough");
        BOOST_CHECK_EQUAL(dref_variant_alias(dref_find_variant("checkers-giveaway")), "suicidecheckers");
        BOOST_CHECK(dref_variant_alias(dref_find_variant("checkers")) == nullptr);
}

BOOST_AUTO_TEST_CASE(AVariantThatIsNotThereHasNothing)
{
        for (auto const v : {-1, dref_num_variants()}) {
                auto column = 0;
                auto row    = 0;
                BOOST_CHECK(dref_variant_name(v) == nullptr);
                BOOST_CHECK(dref_hub_name(v) == nullptr);
                BOOST_CHECK(dref_variant_alias(v) == nullptr);
                BOOST_CHECK_EQUAL(dref_game_type(v, nullptr, 0), -1);
                BOOST_CHECK_EQUAL(dref_width(v), 0);
                BOOST_CHECK_EQUAL(dref_height(v), 0);
                BOOST_CHECK_EQUAL(dref_num_squares(v), 0);
                BOOST_CHECK_EQUAL(dref_locate(v, 1, &column, &row), 0);
                BOOST_CHECK(dref_create(v) == nullptr);
        }
        dref_destroy(nullptr);
}

BOOST_AUTO_TEST_CASE(AVariantHasTheNamesOfHubAndPdn)
{
        auto const game_type = [](char const* variant) -> std::string {
                return test::text_of([&](char* text, int size) -> int { return dref_game_type(dref_find_variant(variant), text, size); });
        };
        BOOST_CHECK_EQUAL(dref_hub_name(dref_find_variant("international")), "normal");
        BOOST_CHECK_EQUAL(dref_hub_name(dref_find_variant("international-breakthrough")), "bt");
        BOOST_CHECK_EQUAL(dref_hub_name(dref_find_variant("checkers-giveaway")), "suicide");
        BOOST_CHECK_EQUAL(dref_hub_name(dref_find_variant("russian-giveaway")), "russian-giveaway");
        BOOST_CHECK_EQUAL(game_type("international"), "20,W,10,10,N2,0");
        BOOST_CHECK_EQUAL(game_type("checkers"), "21,B,8,8,N1,0");
        BOOST_CHECK_EQUAL(game_type("russian"), "25,W,8,8,A0,0");
}

BOOST_AUTO_TEST_CASE(EverySquareHasAPlaceOfItsOwn) // NOLINT(readability-function-cognitive-complexity): the macros of the checks
{
        for (auto v = 0; v < dref_num_variants(); ++v) {
                BOOST_TEST_CONTEXT(dref_variant_name(v))
                {
                        auto const width  = static_cast<std::size_t>(dref_width(v));
                        auto const height = static_cast<std::size_t>(dref_height(v));
                        BOOST_CHECK_EQUAL(width * height, 2 * static_cast<std::size_t>(dref_num_squares(v)));
                        auto taken  = std::vector<bool>(width * height);
                        auto column = -1;
                        auto row    = -1;
                        BOOST_CHECK_EQUAL(dref_locate(v, 0, &column, &row), 0);
                        BOOST_CHECK_EQUAL(dref_locate(v, dref_num_squares(v) + 1, &column, &row), 0);
                        BOOST_CHECK_EQUAL(column, -1);
                        for (auto sq = 1; sq <= dref_num_squares(v); ++sq) {
                                BOOST_REQUIRE(dref_locate(v, sq, &column, &row) == 1);
                                BOOST_REQUIRE(0 <= column and 0 <= row);
                                BOOST_REQUIRE(std::cmp_less(column, width));
                                BOOST_REQUIRE(std::cmp_less(row, height));
                                auto const place = (static_cast<std::size_t>(row) * width) + static_cast<std::size_t>(column);
                                BOOST_CHECK(not taken[place]);
                                taken[place] = true;
                        }
                }
        }
}

BOOST_AUTO_TEST_CASE(ATextThatDoesNotFitIsCutShort)
{
        auto const g = test::create("international", "W:WK1:BK50");
        BOOST_REQUIRE(g != nullptr);
        auto text      = std::array{'?', '?', '?', '?', '?'};
        auto const all = std::string_view("W:BK50:WK1");
        BOOST_CHECK_EQUAL(dref_fen(g.get(), nullptr, 0), static_cast<int>(all.size()));
        BOOST_CHECK_EQUAL(dref_fen(g.get(), text.data(), 0), static_cast<int>(all.size()));
        BOOST_CHECK_EQUAL(text[0], '?');
        BOOST_CHECK_EQUAL(dref_fen(g.get(), text.data(), 4), static_cast<int>(all.size()));
        BOOST_CHECK_EQUAL(std::string_view(text.data()), "W:B");
        BOOST_CHECK_EQUAL(text[4], '?');
}

BOOST_AUTO_TEST_CASE(AMoveThatIsNotThereDoesNothing)
{
        auto const g      = test::create("international");
        auto const before = test::fen(g);
        for (auto const m : {-1, dref_num_moves(g.get())}) {
                BOOST_CHECK_EQUAL(dref_move_from(g.get(), m), 0);
                BOOST_CHECK_EQUAL(dref_move_to(g.get(), m), 0);
                BOOST_CHECK_EQUAL(test::move(g, m, DREF_HUB), "none");
                BOOST_CHECK_EQUAL(dref_make(g.get(), m), 0);
        }
        BOOST_CHECK_EQUAL(dref_move_text(g.get(), 0, 2, nullptr, 0), -1);
        BOOST_CHECK_EQUAL(dref_undo(g.get()), 0);
        for (auto const* const text : {"", "junk", "28-22", "31-27-22", "99999999999999999999-1"}) {
                BOOST_CHECK_EQUAL(dref_find_move(g.get(), text), -1);
        }
        BOOST_CHECK_EQUAL(test::fen(g), before);
}

BOOST_AUTO_TEST_CASE(APositionThatIsNotLegalChangesNothing)
{
        auto const g = test::create("international");
        BOOST_REQUIRE(test::play(g, "32-28 19-23"));
        auto const before = test::fen(g);
        for (auto const* const fen : {"", "junk", "X:W31:B20", "W:W99:B1", "W:W31:B31"}) {
                BOOST_TEST_CONTEXT(fen)
                {
                        BOOST_CHECK_EQUAL(dref_set_fen(g.get(), fen), 0);
                        BOOST_CHECK_EQUAL(test::fen(g), before);
                }
        }
        BOOST_CHECK_EQUAL(dref_undo(g.get()), 1);
}

BOOST_AUTO_TEST_CASE(ACopyIsAGameOfItsOwn)
{
        auto const g = test::create("russian");
        BOOST_REQUIRE(test::play(g, "c3-d4"));
        auto const copy = test::game(dref_clone(g.get()));
        BOOST_REQUIRE(copy != nullptr);
        BOOST_CHECK_EQUAL(dref_variant(copy.get()), dref_find_variant("russian"));
        BOOST_CHECK_EQUAL(test::fen(copy), test::fen(g));
        BOOST_CHECK_EQUAL(dref_undo(copy.get()), 1);
        BOOST_CHECK(test::fen(copy) != test::fen(g));
        BOOST_CHECK_EQUAL(dref_undo(copy.get()), 0);
        BOOST_CHECK_EQUAL(dref_undo(g.get()), 1);
        BOOST_CHECK_EQUAL(test::fen(copy), test::fen(g));
}

BOOST_AUTO_TEST_SUITE_END()
