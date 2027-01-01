//          Copyright Rein Halbersma 2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DREF_SRC_REFEREE_HPP
#define LUDI_DREF_SRC_REFEREE_HPP

#include <ludi/dref.h>      // dref_*
#include <array>            // array
#include <cstddef>          // size_t
#include <format>           // format
#include <initializer_list> // initializer_list
#include <iterator>         // istream_iterator
#include <memory>           // unique_ptr
#include <ranges>           // drop, iota, subrange
#include <sstream>          // istringstream
#include <string>           // string
#include <string_view>      // string_view
#include <utility>          // move
#include <vector>           // vector

// The referee as a program: it answers one line of text with others, as doc/referee.md describes. All that it remembers from
// one line to the next is the variant.
class referee
{
        struct destroy
        {
                void operator()(dref_game* g) const
                {
                        dref_destroy(g);
                }
        };

        using game = std::unique_ptr<dref_game, destroy>;

        game m_start;

public:
        // Every line of the answer ends with a newline, and an empty line has no answer.
        [[nodiscard]] auto answer(std::string const& line)
                -> std::string
        {
                auto in          = std::istringstream(line);
                auto const words = std::vector<std::string>(std::istream_iterator<std::string>(in), {});
                if (words.empty()) {
                        return "";
                }
                if (words.front() == "referee") {
                        return introduction();
                }
                if (words.front() == "variant") {
                        return variant(words.back());
                }
                if (words.front() == "position") {
                        return position(words);
                }
                return error("unknown command " + words.front());
        }

private:
        [[nodiscard]] static auto error(std::string_view what)
                -> std::string
        {
                return std::format("error {}\n", what);
        }

        // The whole of a text that a function writes: first its length, and then the text.
        [[nodiscard]] static auto text_of(auto const& write)
                -> std::string
        {
                auto const size = write(nullptr, 0) + 1;
                auto text       = std::string(static_cast<std::size_t>(size), '\0');
                static_cast<void>(write(text.data(), size));
                text.pop_back();
                return text;
        }

        [[nodiscard]] static auto fen(dref_game const* g)
                -> std::string
        {
                return text_of([&](char* text, int size) -> int { return dref_fen(g, text, size); });
        }

        [[nodiscard]] static auto introduction()
                -> std::string
        {
                auto lines = std::format("id name ludi-dref {}\nid author Rein Halbersma\n", dref_version());
                for (auto const v : std::views::iota(0, dref_num_variants())) {
                        auto const name = std::string_view(dref_variant_name(v));
                        lines += std::format("variant {}", name);
                        for (char const* other : {dref_hub_name(v), dref_variant_alias(v)}) {
                                if (other != nullptr and other != name) {
                                        lines += std::format(" {}", other);
                                }
                        }
                        lines += '\n';
                }
                return lines + "refereeok\n";
        }

        [[nodiscard]] auto variant(std::string const& name)
                -> std::string
        {
                auto const v = dref_find_variant(name.c_str());
                auto start   = game(dref_create(v));
                if (start == nullptr) {
                        return error("unknown variant " + name);
                }
                m_start         = std::move(start);
                auto const type = text_of([&](char* text, int size) -> int { return dref_game_type(v, text, size); });
                return std::format("board {} {}\ntag GameType {}\nstartpos {}\n", dref_width(v), dref_height(v), type, fen(m_start.get()));
        }

        // position startpos|fen FEN [moves MOVE...]
        [[nodiscard]] auto position(std::vector<std::string> const& words) const
                -> std::string
        {
                if (m_start == nullptr) {
                        return error("position before variant");
                }
                auto const g = game(dref_clone(m_start.get()));
                auto word    = words.begin() + 1;
                if (word != words.end() and *word == "startpos") {
                        ++word;
                } else if (words.end() - word >= 2 and *word == "fen") {
                        if (dref_set_fen(g.get(), word[1].c_str()) == 0) {
                                return error("no such position " + word[1]);
                        }
                        word += 2;
                } else {
                        return error("position without startpos or fen");
                }
                if (word != words.end() and *word != "moves") {
                        return error("unknown word " + *word);
                }
                for (auto const& move : std::ranges::subrange(word, words.end()) | std::views::drop(1)) {
                        if (dref_make(g.get(), dref_find_move(g.get(), move.c_str())) == 0) {
                                return std::format("illegal {}\n", move);
                        }
                }
                return state(g.get());
        }

        [[nodiscard]] static auto state(dref_game const* g)
                -> std::string
        {
                auto const board = fen(g);
                auto lines       = std::format("position {}\nturn {}\nmoves", board, board.starts_with('W') ? "white" : "black");
                for (auto const m : std::views::iota(0, dref_num_moves(g))) {
                        auto const notation = [&](dref_notation n) -> std::string {
                                return text_of([&](char* text, int size) -> int { return dref_move_text(g, m, n, text, size); });
                        };
                        auto const full  = notation(DREF_HUB);
                        auto const brief = notation(DREF_PDN);
                        lines += full == brief ? std::format(" {}", full) : std::format(" {}={}", full, brief);
                }
                constexpr auto names      = std::array<std::string_view, 4>{"none", "white", "black", "draw"};
                constexpr auto max_reason = 80UZ;
                auto reason               = std::array<char, max_reason>();
                auto const verdict        = dref_judge(g, reason.data(), static_cast<int>(reason.size()));
                return lines + std::format("\nresult {}{}{}\n", names.at(static_cast<std::size_t>(verdict)), verdict == DREF_ONGOING ? "" : " ", reason.data());
        }
};

#endif // LUDI_DREF_SRC_REFEREE_HPP
