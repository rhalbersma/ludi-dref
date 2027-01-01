//          Copyright Rein Halbersma 2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include "game.hpp"         // entry, game, large_boards, lettered_boards, numbered_boards
#include "guarded.hpp"      // guarded
#include <ludi/dref.h>      // dref_*
#include <algorithm>        // copy_n, min
#include <array>            // array
#include <cstddef>          // ptrdiff_t, size_t
#include <initializer_list> // initializer_list
#include <memory>           // make_unique, unique_ptr
#include <ranges>           // iota
#include <span>             // span
#include <string_view>      // string_view

struct dref_game
{
        int variant;
        std::unique_ptr<game> played;
};

namespace {

[[nodiscard]] auto tables()
        -> std::array<std::span<entry const>, 3>
{
        return {large_boards(), numbered_boards(), lettered_boards()};
}

[[nodiscard]] auto num_variants()
        -> int
{
        auto n = 0UZ;
        for (auto const table : tables()) {
                n += table.size();
        }
        return static_cast<int>(n);
}

// The same for a function of a variant, which fails when there is no such one.
template<class T>
[[nodiscard]] auto of_variant(int variant, T failure, auto const& fun) noexcept
        -> T
{
        return guarded(failure, [&] -> T {
                auto rest = variant;
                for (auto const table : tables()) {
                        auto const size = static_cast<int>(table.size());
                        if (0 <= rest and rest < size) {
                                return fun(table[static_cast<std::size_t>(rest)]);
                        }
                        rest -= size;
                }
                return failure;
        });
}

[[nodiscard]] auto has_move(dref_game const& g, int move)
        -> bool
{
        return 0 <= move and move < g.played->num_moves();
}

[[nodiscard]] auto write(std::string_view source, char* text, int size)
        -> int
{
        if (text != nullptr and size > 0) {
                auto const n                                                                   = std::min(source.size(), static_cast<std::size_t>(size) - 1);
                *std::ranges::copy_n(source.begin(), static_cast<std::ptrdiff_t>(n), text).out = '\0';
        }
        return static_cast<int>(source.size());
}

} // namespace

auto dref_interface()
        -> int
{
        return DREF_INTERFACE;
}

auto dref_version()
        -> char const*
{
        return LUDI_DREF_VERSION;
}

auto dref_num_variants()
        -> int
{
        return num_variants();
}

auto dref_variant_name(int variant)
        -> char const*
{
        return of_variant<char const*>(variant, nullptr, [](entry const& e) -> char const* { return e.name; });
}

auto dref_variant_alias(int variant)
        -> char const*
{
        return of_variant<char const*>(variant, nullptr, [](entry const& e) -> char const* { return e.alias; });
}

auto dref_find_variant(char const* name)
        -> int
{
        if (name == nullptr) {
                return -1;
        }
        for (auto const v : std::views::iota(0, num_variants())) {
                for (char const* known : {dref_variant_name(v), dref_hub_name(v), dref_variant_alias(v)}) {
                        if (known != nullptr and std::string_view(name) == known) {
                                return v;
                        }
                }
        }
        return -1;
}

auto dref_hub_name(int variant)
        -> char const*
{
        return of_variant<char const*>(variant, nullptr, [](entry const& e) -> char const* { return e.hub_name; });
}

auto dref_game_type(int variant, char* text, int size)
        -> int
{
        return of_variant(variant, -1, [&](entry const& e) -> int { return write(e.game_type(), text, size); });
}

auto dref_width(int variant)
        -> int
{
        return of_variant(variant, 0, [](entry const& e) -> int { return e.width; });
}

auto dref_height(int variant)
        -> int
{
        return of_variant(variant, 0, [](entry const& e) -> int { return e.height; });
}

auto dref_num_squares(int variant)
        -> int
{
        return of_variant(variant, 0, [](entry const& e) -> int { return e.num_squares; });
}

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters): the interface has them in this order
auto dref_locate(int variant, int square, int* column, int* row)
        -> int
{
        return of_variant(variant, 0, [&](entry const& e) -> int {
                if (square < 1 or e.num_squares < square) {
                        return 0;
                }
                auto const at = e.locate(square);
                *column       = at.column;
                *row          = at.row;
                return 1;
        });
}

auto dref_create(int variant)
        -> dref_game*
{
        return of_variant<dref_game*>(variant, nullptr, [&](entry const& e) -> dref_game* {
                return std::make_unique<dref_game>(variant, e.create()).release();
        });
}

auto dref_clone(dref_game const* game)
        -> dref_game*
{
        return guarded<dref_game*>(nullptr, [&] -> dref_game* {
                return std::make_unique<dref_game>(game->variant, game->played->clone()).release();
        });
}

auto dref_destroy(dref_game const* game)
        -> void
{
        delete game;
}

auto dref_variant(dref_game const* game)
        -> int
{
        return game->variant;
}

auto dref_set_fen(dref_game* game, char const* fen)
        -> int
{
        return guarded(0, [&] -> int { return game->played->set_fen(fen) ? 1 : 0; });
}

auto dref_fen(dref_game const* game, char* text, int size)
        -> int
{
        return guarded(-1, [&] -> int { return write(game->played->fen(), text, size); });
}

auto dref_squares(dref_game const* game, char* text, int size)
        -> int
{
        return guarded(-1, [&] -> int { return write(game->played->squares(), text, size); });
}

auto dref_hub_position(dref_game const* game, char* text, int size)
        -> int
{
        return guarded(-1, [&] -> int { return write(game->played->hub_position(), text, size); });
}

auto dref_num_moves(dref_game const* game)
        -> int
{
        return game->played->num_moves();
}

auto dref_move_from(dref_game const* game, int move)
        -> int
{
        return guarded(0, [&] -> int { return has_move(*game, move) ? game->played->from(move) : 0; });
}

auto dref_move_to(dref_game const* game, int move)
        -> int
{
        return guarded(0, [&] -> int { return has_move(*game, move) ? game->played->dest(move) : 0; });
}

auto dref_move_text(dref_game const* game, int move, int notation, char* text, int size)
        -> int
{
        return guarded(-1, [&] -> int {
                if (not has_move(*game, move) or (notation != DREF_HUB and notation != DREF_PDN)) {
                        return -1;
                }
                return write(notation == DREF_HUB ? game->played->hub(move) : game->played->pdn(move), text, size);
        });
}

auto dref_find_move(dref_game const* game, char const* text)
        -> int
{
        return guarded(-1, [&] -> int { return game->played->find(text); });
}

auto dref_make(dref_game* game, int move)
        -> int
{
        return guarded(0, [&] -> int {
                if (not has_move(*game, move)) {
                        return 0;
                }
                game->played->make(move);
                return 1;
        });
}

auto dref_undo(dref_game* game)
        -> int
{
        return guarded(0, [&] -> int { return game->played->undo() ? 1 : 0; });
}

// NOLINTNEXTLINE(google-runtime-int): the interface is C, whose integer of 64 bits this is
auto dref_perft(dref_game const* game, int move, int depth, int every_order)
        -> long long
{
        return guarded(-1LL, [&] -> long long { return has_move(*game, move) and depth > 0 ? game->played->perft(move, depth, every_order != 0) : -1; });
}

auto dref_judge(dref_game const* game, char* reason, int size)
        -> int
{
        return guarded(-1, [&] -> int {
                auto const end = game->played->judge();
                static_cast<void>(write(end.reason, reason, size));
                return end.verdict;
        });
}
