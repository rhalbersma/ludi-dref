//          Copyright Rein Halbersma 2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include "guarded.hpp"              // guarded
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK_EQUAL
#include <vector>                   // vector

BOOST_AUTO_TEST_SUITE(Guarded)

BOOST_AUTO_TEST_CASE(NothingThatIsThrownReachesTheCaller)
{
        BOOST_CHECK_EQUAL(guarded(-1, [] -> int { return 2; }), 2);
        BOOST_CHECK_EQUAL(guarded(-1, [] -> int { return std::vector<int>().at(0); }), -1);
}

BOOST_AUTO_TEST_SUITE_END()
