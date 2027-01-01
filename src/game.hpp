//          Copyright Rein Halbersma 2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DREF_SRC_GAME_HPP
#define LUDI_DREF_SRC_GAME_HPP

#include <ludi/dref.h> // dref_verdict
#include <memory>      // unique_ptr
#include <span>        // span
#include <string>      // string
#include <string_view> // string_view

// A game of any variant.
class game
{
public:
        virtual ~game();

        struct ending
        {
                dref_verdict verdict = DREF_ONGOING;
                std::string reason;
        };

        [[nodiscard]] virtual auto clone() const -> std::unique_ptr<game>                          = 0;
        [[nodiscard]] virtual auto set_fen(std::string_view fen) -> bool                           = 0;
        [[nodiscard]] virtual auto fen() const -> std::string                                      = 0;
        [[nodiscard]] virtual auto squares() const -> std::string                                  = 0;
        [[nodiscard]] virtual auto hub_position() const -> std::string                             = 0;
        [[nodiscard]] virtual auto num_moves() const -> int                                        = 0;
        [[nodiscard]] virtual auto from(int move) const -> int                                     = 0;
        [[nodiscard]] virtual auto dest(int move) const -> int                                     = 0;
        [[nodiscard]] virtual auto hub(int move) const -> std::string                              = 0;
        [[nodiscard]] virtual auto pdn(int move) const -> std::string                              = 0;
        [[nodiscard]] virtual auto find(std::string_view text) const -> int                        = 0;
        virtual void make(int move)                                                                = 0;
        [[nodiscard]] virtual auto undo() -> bool                                                  = 0;
        [[nodiscard]] virtual auto perft(int move, int depth, bool every_order) const -> long long = 0;
        [[nodiscard]] virtual auto judge() const -> ending                                         = 0;

protected:
        // Copied and moved as a whole only, by the class that derives from it.
        game()                               = default;
        game(game const&)                    = default;
        game(game&&)                         = default;
        auto operator=(game const&) -> game& = default;
        auto operator=(game&&) -> game&      = default;
};

struct location
{
        int column;
        int row;
};

// What there is to know of a variant without playing it.
struct entry
{
        char const* name;
        char const* hub_name;
        char const* alias;
        int width;
        int height;
        int num_squares;
        auto (*game_type)() -> std::string;
        auto (*locate)(int square) -> location;
        auto (*create)() -> std::unique_ptr<game>;
};

[[nodiscard]] auto large_boards() -> std::span<entry const>;
[[nodiscard]] auto numbered_boards() -> std::span<entry const>;
[[nodiscard]] auto lettered_boards() -> std::span<entry const>;

#endif // LUDI_DREF_SRC_GAME_HPP
