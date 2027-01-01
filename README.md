# A referee for draughts and checkers

[![Project Status: Active](https://www.repostatus.org/badges/latest/active.svg)](https://www.repostatus.org/#active)
[![License](https://img.shields.io/badge/license-Boost-blue.svg)](https://opensource.org/licenses/BSL-1.0)
[![Language](https://img.shields.io/badge/language-C-blue.svg)](https://en.cppreference.com/w/c)
[![Standard](https://img.shields.io/badge/c%2B%2B-23-blue.svg)](https://en.wikipedia.org/wiki/C%2B%2B#Standardization)
[![OpenSSF Scorecard](https://api.scorecard.dev/projects/github.com/rhalbersma/ludi-dref/badge)](https://scorecard.dev/viewer/?uri=github.com/rhalbersma/ludi-dref)

ludi-dref is a small shared library that knows the rules of twelve draughts and checkers variants, each with three goals:
the legal moves of a position, and when a game is over and who won it. Its interface is plain C, so that a program in any
language can load it at run time, as a tournament manager does that knows nothing of draughts itself. The rules are those
of [ludi-dctl](https://github.com/rhalbersma/ludi-dctl), which is C++23 and is compiled into the library, so that a
program that uses ludi-dref needs neither a C++ compiler nor Boost.

On its [perft page](https://rhalbersma.github.io/ludi-dref/perft/) the library runs in your browser and counts the ways to
play a number of moves from any position of a variant, the usual test of a move generator.

ludi-dref is one of the ludi libraries for board games, beside [ludi-geom](https://github.com/rhalbersma/ludi-geom),
[ludi-tree](https://github.com/rhalbersma/ludi-tree) and ludi-dctl.

It is also a program, `dref`, that answers the same questions in text, as an engine answers a tournament manager:
[The referee protocol](doc/referee.md) describes it. A program that uses it loads nothing and links with nothing.

## Variants

A variant has the name of its rules, and one more word if it has another goal than to take all pieces or block them:

| Name | Goal |
| :--- | :--- |
| `checkers` | the usual one |
| `checkers-giveaway` | to lose all your pieces, or to have no moves left |
| `checkers-breakthrough` | to get the first king |

So there are three of each of these twelve:

| Board | Names |
| :---- | :---- |
| 10x10 | `international`, `killer`, `frisian`, `frysk` |
| 8x8 | `checkers`, `italian`, `pool`, `spanish`, `russian`, `brazilian`, `czech`, `thai` |

`frysk` is Frysk!, which is Frisian with five men each. Some have other names too, which the library also reads:

| Name | Other names |
| :--- | :---------- |
| `international` | `normal` |
| `international-giveaway` | `losing` |
| `international-breakthrough` | `bt`, `breakthrough` |
| `checkers-giveaway` | `suicide`, `suicidecheckers` |
| `checkers-breakthrough` | `kingscourt` |

`normal`, `losing` and `bt` are those of the [Hub protocol](https://github.com/rhalbersma/hub/blob/master/protocol.txt), and
[Draughts engines over Hub](doc/hub.md) is for the authors of engines that want to play the variants that it does not have.

## Usage

The whole interface is in one header, [`<ludi/dref.h>`](include/ludi/dref.h), whose comments say what each function
does. A game is a handle, and a text goes into a buffer of the caller. Here in C++:

```cpp
#include <ludi/dref.h>

// Plays the first legal move until the rules end the game, and says who won.
inline auto play_a_game(char const* variant)
        -> int
{
        auto* const game = dref_create(dref_find_variant(variant));
        if (game == nullptr) {
                return -1;
        }
        while (dref_judge(game, nullptr, 0) == DREF_ONGOING) {
                dref_make(game, 0);
        }
        auto const verdict = dref_judge(game, nullptr, 0);
        dref_destroy(game);
        return verdict;
}
```

A program that loads the library at run time compares `dref_interface()` with the `DREF_INTERFACE` it was compiled with,
before it calls anything else.

## Requirements

To use the library:

- A C compiler, or any language that can call C

To build it:

- A conforming [C++23](https://wg21.link/N4950) compiler
- CMake 4.2 or later
- [Boost](https://www.boost.org/) 1.92 or later, of which only headers are needed

CI covers the toolchains in the table below, and no older ones.

## Installation

[A release](https://github.com/rhalbersma/ludi-dref/releases) has the program `dref` and the shared library ready to use, the
latter with its header and its CMake package, for Windows (x64 and x86), Linux (x64, glibc 2.38 or later) and macOS (arm64, 14 or later). To build it
yourself:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DLUDI_DREF_STATIC_RUNTIME=ON
cmake --build build --parallel
cmake --install build --prefix <folder>
```

This makes `ludi_dref.dll`, `libludi_dref.so` or `libludi_dref.dylib`, and the program. With `LUDI_DREF_STATIC_RUNTIME`
those for Windows and Linux hold the C++ runtime, so that they run where the compiler is not installed; without it they need that of the compiler.
`LUDI_DREF_SHARED=OFF` makes a static library. The program `dref`, or `dref.exe`, is one file that needs no other, and
`LUDI_DREF_PROGRAM=OFF` leaves it out.

In CMake, `find_package(ludi-dref 0.3.0 CONFIG REQUIRED)`, `add_subdirectory(external/ludi-dref)` and `FetchContent` all
provide the target `ludi::dref`:

```cmake
include(FetchContent)
FetchContent_Declare(
    ludi-dref
    GIT_REPOSITORY https://github.com/rhalbersma/ludi-dref.git
    GIT_TAG v0.3.0 # The newest release; main carries what has merged since.
)
FetchContent_MakeAvailable(ludi-dref)

target_link_libraries(my_target PRIVATE ludi::dref)
```

## Continuous Integration

We continuously test the stable, qualification, and development branches of the
major [C++23](https://wg21.link/N4950) toolchains (compilers and standard
libraries) in both Debug and Release mode:

<!-- cpp-ci: begin of what renders from .github/cpp-ci.toml -->

| Platform | Compiler | Standard Library | Stable | Qualification | Development | Status |
| :------- | :------- | :--------------- | :----- | :------------ | :---------- | :----- |
| Linux | GCC | libstdc++ | 15 | 16 | 17-SVN | [![GCC](https://github.com/rhalbersma/ludi-dref/actions/workflows/gcc.yml/badge.svg)](https://github.com/rhalbersma/ludi-dref/actions/workflows/gcc.yml) |
| Windows | MinGW | libstdc++ | 15 | 16 | — | [![MinGW](https://github.com/rhalbersma/ludi-dref/actions/workflows/mingw.yml/badge.svg)](https://github.com/rhalbersma/ludi-dref/actions/workflows/mingw.yml) |
| Linux | Clang | libstdc++ | 22 (libstdc++ 15) | 23 (libstdc++ 16) | 24-SVN (libstdc++ 17-SVN) | [![Clang](https://github.com/rhalbersma/ludi-dref/actions/workflows/clang.yml/badge.svg)](https://github.com/rhalbersma/ludi-dref/actions/workflows/clang.yml) |
| Linux | Clang | libc++ | 22 | 23 | 24-SVN | [![Clang libc++](https://github.com/rhalbersma/ludi-dref/actions/workflows/clang-libc%2B%2B.yml/badge.svg)](https://github.com/rhalbersma/ludi-dref/actions/workflows/clang-libc%2B%2B.yml) |
| macOS | Apple Clang | libc++ | 17.0.0 (Xcode 16.4) | 21.0.0 (Xcode 26.6) | — | [![Apple Clang](https://github.com/rhalbersma/ludi-dref/actions/workflows/apple-clang.yml/badge.svg)](https://github.com/rhalbersma/ludi-dref/actions/workflows/apple-clang.yml) |
| Windows | Clang-CL | MSVC | 19.1.5 (VS 2022) | 20.1.8 (VS 2026) | 20.1.8 (VS 2026-Preview) | [![Clang-CL](https://github.com/rhalbersma/ludi-dref/actions/workflows/clang-cl.yml/badge.svg)](https://github.com/rhalbersma/ludi-dref/actions/workflows/clang-cl.yml) |
| Windows | MSVC | MSVC | 2022 | 2026 | 2026-Preview | [![MSVC](https://github.com/rhalbersma/ludi-dref/actions/workflows/msvc.yml/badge.svg)](https://github.com/rhalbersma/ludi-dref/actions/workflows/msvc.yml) |

Beyond the three rungs, each of these targets builds with one toolchain release and runs the tests where the target runs:

| Target | Compiler | Standard Library | Release | Tests run under | Status |
| :----- | :------- | :--------------- | :------ | :-------------- | :----- |
| s390x | GCC | libstdc++ | 15 | `qemu-s390x` | [![s390x](https://github.com/rhalbersma/ludi-dref/actions/workflows/s390x.yml/badge.svg)](https://github.com/rhalbersma/ludi-dref/actions/workflows/s390x.yml) |
| WebAssembly | Emscripten | libc++ | 6.0.12 | node | [![Emscripten](https://github.com/rhalbersma/ludi-dref/actions/workflows/emscripten.yml/badge.svg)](https://github.com/rhalbersma/ludi-dref/actions/workflows/emscripten.yml) |
| Android | Clang | libc++ | NDK r30 | API 35, 36, 37, under `qemu-aarch64` | [![Android](https://github.com/rhalbersma/ludi-dref/actions/workflows/android.yml/badge.svg)](https://github.com/rhalbersma/ludi-dref/actions/workflows/android.yml) |
| iOS | Apple Clang | libc++ | Xcode 26.3, 26.6, 27 | iOS 18, 26, 27, in the Simulator | [![iOS](https://github.com/rhalbersma/ludi-dref/actions/workflows/ios.yml/badge.svg)](https://github.com/rhalbersma/ludi-dref/actions/workflows/ios.yml) |

<!-- cpp-ci: end of what renders from .github/cpp-ci.toml -->

[CONTRIBUTING.md](CONTRIBUTING.md#the-ci-matrix) says what each channel is, and which legs run beyond the table.

Beyond the compilers, CI holds coverage at 100%, consumes the library through `find_package`, `add_subdirectory` and
`FetchContent`, runs the sanitizers, and analyzes the code with Clang-Tidy, MSVC's `/analyze` and CodeQL:

[![Coverage](https://codecov.io/gh/rhalbersma/ludi-dref/branch/main/graph/badge.svg)](https://codecov.io/gh/rhalbersma/ludi-dref)
[![Consumption](https://github.com/rhalbersma/ludi-dref/actions/workflows/consumption.yml/badge.svg)](https://github.com/rhalbersma/ludi-dref/actions/workflows/consumption.yml)
[![Sanitizers](https://github.com/rhalbersma/ludi-dref/actions/workflows/sanitizers.yml/badge.svg)](https://github.com/rhalbersma/ludi-dref/actions/workflows/sanitizers.yml)
[![Clang-Tidy](https://github.com/rhalbersma/ludi-dref/actions/workflows/clang-tidy.yml/badge.svg)](https://github.com/rhalbersma/ludi-dref/actions/workflows/clang-tidy.yml)
[![MSVC-Analyze](https://github.com/rhalbersma/ludi-dref/actions/workflows/msvc-analyze.yml/badge.svg)](https://github.com/rhalbersma/ludi-dref/actions/workflows/msvc-analyze.yml)
[![CodeQL](https://github.com/rhalbersma/ludi-dref/actions/workflows/codeql.yml/badge.svg)](https://github.com/rhalbersma/ludi-dref/actions/workflows/codeql.yml)

## License

<pre>
         Copyright Rein Halbersma 2026.
Distributed under the <a href="http://www.boost.org/users/license.html">Boost Software License, Version 1.0</a>.
   (See accompanying file LICENSE_1_0.txt or copy at
         <a href="http://www.boost.org/LICENSE_1_0.txt">http://www.boost.org/LICENSE_1_0.txt</a>)
</pre>
