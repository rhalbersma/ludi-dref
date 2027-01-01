//          Copyright Rein Halbersma 2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include "guarded.hpp" // guarded
#include "referee.hpp" // referee
#include <iostream>    // cin, cout, flush
#include <string>      // getline, string

// dref: the referee on standard input and output, until it reads quit or the input ends.
auto main()
        -> int
{
        return guarded(1, [] -> int {
                auto judge = referee();
                for (auto line = std::string(); std::getline(std::cin, line) and not line.starts_with("quit");) {
                        std::cout << judge.answer(line) << std::flush;
                }
                return 0;
        });
}
