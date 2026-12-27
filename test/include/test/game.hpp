//          Copyright Rein Halbersma 2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DREF_TEST_GAME_HPP
#define LUDI_DREF_TEST_GAME_HPP

#include <ludi/dref.h> // dref_*
#include <algorithm>   // all_of
#include <array>       // array
#include <cstddef>     // size_t
#include <memory>      // unique_ptr
#include <ranges>      // istream
#include <sstream>     // istringstream
#include <string>      // string
#include <utility>     // move

namespace test {

struct destroy
{
        void operator()(dref_game* g) const
        {
                dref_destroy(g);
        }
};

using game = std::unique_ptr<dref_game, destroy>;

[[nodiscard]] inline auto create(char const* variant)
        -> game
{
        return game(dref_create(dref_find_variant(variant)));
}

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters): a variant is not a position
[[nodiscard]] inline auto create(char const* variant, char const* fen)
        -> game
{
        auto g = create(variant);
        return g != nullptr and dref_set_fen(g.get(), fen) == 1 ? std::move(g) : nullptr;
}

// The whole of a text that a function writes: first its length, and then the text.
template<class Fun>
[[nodiscard]] auto text_of(Fun fun)
        -> std::string
{
        auto const n = fun(nullptr, 0);
        if (n < 0) {
                return "none";
        }
        auto text = std::string(static_cast<std::size_t>(n) + 1, '\0');
        static_cast<void>(fun(text.data(), n + 1));
        text.pop_back();
        return text;
}

[[nodiscard]] inline auto fen(game const& g)
        -> std::string
{
        return text_of([&](char* text, int size) -> int { return dref_fen(g.get(), text, size); });
}

[[nodiscard]] inline auto squares(game const& g)
        -> std::string
{
        return text_of([&](char* text, int size) -> int { return dref_squares(g.get(), text, size); });
}

[[nodiscard]] inline auto hub_position(game const& g)
        -> std::string
{
        return text_of([&](char* text, int size) -> int { return dref_hub_position(g.get(), text, size); });
}

[[nodiscard]] inline auto move(game const& g, int number, dref_notation notation)
        -> std::string
{
        return text_of([&](char* text, int size) -> int { return dref_move_text(g.get(), number, notation, text, size); });
}

[[nodiscard]] inline auto reason(game const& g)
        -> std::string
{
        auto text = std::array<char, 64>();
        static_cast<void>(dref_judge(g.get(), text.data(), static_cast<int>(text.size())));
        return text.data();
}

// Whether each move in turn is legal, as they are made. There are spaces in between.
[[nodiscard]] inline auto play(game const& g, char const* moves)
        -> bool
{
        auto in = std::istringstream(moves);
        return std::ranges::all_of(std::views::istream<std::string>(in), [&](std::string const& text) -> bool { return dref_make(g.get(), dref_find_move(g.get(), text.c_str())) == 1; });
}

} // namespace test

#endif // LUDI_DREF_TEST_GAME_HPP
