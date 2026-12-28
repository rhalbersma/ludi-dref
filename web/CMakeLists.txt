#          Copyright Rein Halbersma 2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

# The library as the WebAssembly module of the site's perft page, built with Emscripten:
#   cmake --install build --component site --prefix doc
# puts it beside the page's scripts, before MkDocs builds the site.

# Only an executable makes a module, and an executable wants a source.
file(CONFIGURE OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/module.cpp CONTENT "")
add_executable(ludi-dref-web ${CMAKE_CURRENT_BINARY_DIR}/module.cpp)
target_link_libraries(ludi-dref-web PRIVATE ludi::dref)

set(
    functions
    malloc
    free
    dref_version
    dref_num_variants
    dref_variant_name
    dref_find_variant
    dref_width
    dref_height
    dref_num_squares
    dref_locate
    dref_create
    dref_destroy
    dref_set_fen
    dref_fen
    dref_squares
    dref_num_moves
    dref_move_text
    dref_move_from
    dref_move_to
    dref_make
    dref_undo
    dref_perft
)
list(TRANSFORM functions PREPEND "_")
list(JOIN functions "," functions)
target_link_options(
    ludi-dref-web PRIVATE
    --no-entry
    -sMODULARIZE
    -sEXPORT_ES6
    -sALLOW_MEMORY_GROWTH
    -sSTACK_SIZE=1MB
    -sEXPORTED_FUNCTIONS=${functions}
    -sEXPORTED_RUNTIME_METHODS=UTF8ToString,stringToNewUTF8,HEAP32
)
set_target_properties(ludi-dref-web PROPERTIES OUTPUT_NAME ludi_dref SUFFIX .mjs)

install(
    FILES
        $<TARGET_FILE:ludi-dref-web>
        $<TARGET_FILE_DIR:ludi-dref-web>/ludi_dref.wasm
    DESTINATION perft
    COMPONENT site
    EXCLUDE_FROM_ALL
)
