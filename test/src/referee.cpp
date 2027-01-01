//          Copyright Rein Halbersma 2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include "referee.hpp"              // referee
#include <ludi/dref.h>              // dref_*
#include <test/game.hpp>            // create, fen, move
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                // count
#include <ranges>                   // iota
#include <string>                   // string

BOOST_AUTO_TEST_SUITE(Referee)

BOOST_AUTO_TEST_CASE(ItListsTheVariants)
{
        auto const text = referee().answer("referee");
        BOOST_CHECK(text.starts_with(std::string("id name ludi-dref ") + dref_version() + "\nid author "));
        BOOST_CHECK(text.contains("\nvariant international normal\nvariant international-giveaway losing\nvariant international-breakthrough bt breakthrough\nvariant killer\n"));
        BOOST_CHECK(text.ends_with("\nvariant thai-breakthrough\nrefereeok\n"));
        BOOST_CHECK_EQUAL(std::ranges::count(text, '\n'), dref_num_variants() + 3);
}

BOOST_AUTO_TEST_CASE(AVariantHasABoardATagAndAStart)
{
        auto r = referee();
        BOOST_CHECK_EQUAL(
                r.answer("variant frisian"),
                "board 10 10\ntag GameType 40,W,10,10,N2,0\nstartpos W:B1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20:W31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50\n"
        );
        BOOST_CHECK(r.answer("variant checkers").starts_with("board 8 8\ntag GameType 21,B,8,8,N1,0\nstartpos B:"));
}

BOOST_AUTO_TEST_CASE(APositionComesWithItsMovesAndTheResult)
{
        auto r = referee();
        static_cast<void>(r.answer("variant international"));
        BOOST_CHECK_EQUAL(
                r.answer("position fen W:W28,K50:B23,13,8 moves 28x19x23"),
                "position B:B8,13:W19,K50\nturn black\nmoves 13x24x19=13x24\nresult none\n"
        );
        // A move may be in either notation.
        BOOST_CHECK_EQUAL(r.answer("position fen W:W28,K50:B23,13,8 moves 28x19"), r.answer("position fen W:W28,K50:B23,13,8 moves 28x19x23"));
        BOOST_CHECK_EQUAL(r.answer("position fen W:W6:B45 moves"), "position W:B45:W6\nturn white\nmoves 6-1\nresult none\n");
        BOOST_CHECK_EQUAL(r.answer("position fen B:W28:B"), "position B:W28\nturn black\nmoves\nresult white no moves left\n");
        BOOST_CHECK_EQUAL(r.answer("position fen W:W:B28"), "position W:B28\nturn white\nmoves\nresult black no moves left\n");
}

BOOST_AUTO_TEST_CASE(ItAgreesWithTheLibraryInEveryVariant)
{
        for (auto const v : std::views::iota(0, dref_num_variants())) {
                auto const name = std::string(dref_variant_name(v));
                auto r          = referee();
                auto const g    = test::create(name.c_str());
                BOOST_CHECK(r.answer("variant " + name).ends_with("startpos " + test::fen(g) + "\n"));
                auto line = std::string("position startpos moves");
                for (auto ply = 0; ply < 40 and dref_judge(g.get(), nullptr, 0) == DREF_ONGOING; ++ply) {
                        auto const number = ply % dref_num_moves(g.get());
                        line += " " + test::move(g, number, DREF_HUB);
                        BOOST_CHECK_EQUAL(dref_make(g.get(), number), 1);
                        auto const text = r.answer(line);
                        BOOST_CHECK(text.starts_with("position " + test::fen(g) + "\nturn "));
                        BOOST_CHECK(text.contains(dref_judge(g.get(), nullptr, 0) == DREF_ONGOING ? "\nresult none\n" : "\nresult "));
                }
        }
}

BOOST_AUTO_TEST_CASE(ADrawCountsThePositionsSinceTheStart)
{
        auto r = referee();
        static_cast<void>(r.answer("variant international"));
        auto const start = std::string("position fen W:WK46,K47:BK1,K2 moves");
        auto const round = std::string(" 46-41 1-7 41-46 7-1");
        BOOST_CHECK(r.answer(start + round).ends_with("\nresult none\n"));
        BOOST_CHECK(r.answer(std::string(start).append(round).append(round)).ends_with("\nresult draw 3-fold repetition\n"));
}

BOOST_AUTO_TEST_CASE(WhatItCannotAnswerChangesNothing)
{
        auto r = referee();
        BOOST_CHECK_EQUAL(r.answer(""), "");
        BOOST_CHECK_EQUAL(r.answer("position startpos"), "error position before variant\n");
        BOOST_CHECK_EQUAL(r.answer("variant kingscourt"), r.answer("variant checkers-breakthrough"));
        BOOST_CHECK(r.answer("variant frysk").ends_with("startpos W:B1,2,3,4,5:W46,47,48,49,50\n"));
        BOOST_CHECK_EQUAL(r.answer("variant chess"), "error unknown variant chess\n");
        BOOST_CHECK_EQUAL(r.answer("variant"), "error unknown variant variant\n");
        static_cast<void>(r.answer("variant checkers"));
        auto const start = r.answer("position startpos");
        BOOST_CHECK_EQUAL(r.answer("variant chess"), "error unknown variant chess\n");
        BOOST_CHECK_EQUAL(r.answer("uci"), "error unknown command uci\n");
        BOOST_CHECK_EQUAL(r.answer("position"), "error position without startpos or fen\n");
        BOOST_CHECK_EQUAL(r.answer("position fen"), "error position without startpos or fen\n");
        BOOST_CHECK_EQUAL(r.answer("position here now"), "error position without startpos or fen\n");
        BOOST_CHECK_EQUAL(r.answer("position fen W:W1,1:B"), "error no such position W:W1,1:B\n");
        BOOST_CHECK_EQUAL(r.answer("position startpos 11-15"), "error unknown word 11-15\n");
        BOOST_CHECK_EQUAL(r.answer("position startpos moves 11-15 11-15"), "illegal 11-15\n");
        BOOST_CHECK_EQUAL(r.answer("position startpos\r"), start);
}

BOOST_AUTO_TEST_SUITE_END()
