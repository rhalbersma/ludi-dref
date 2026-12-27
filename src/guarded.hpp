//          Copyright Rein Halbersma 2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_DREF_SRC_GUARDED_HPP
#define LUDI_DREF_SRC_GUARDED_HPP

// What a function returns, or what it returns when it fails: nothing that is thrown reaches a caller in C.
template<class T>
[[nodiscard]] auto guarded(T failure, auto const& fun) noexcept
        -> T
{
        try {
                return fun();
        } catch (...) {
                return failure;
        }
}

#endif // LUDI_DREF_SRC_GUARDED_HPP
