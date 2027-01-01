//          Copyright Rein Halbersma 2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

// <ludi/dref.h> for JavaScript, over the WebAssembly module that web/CMakeLists.txt makes.

import load from "./ludi_dref.mjs";

const PDN = 1;
const module = await load();

// The whole of a text that a function writes into a buffer.
function text(write) {
    const size = write(0, 0) + 1;
    if (size === 0) {
        return null;
    }
    const buffer = module._malloc(size);
    write(buffer, size);
    const result = module.UTF8ToString(buffer);
    module._free(buffer);
    return result;
}

export const version = module.UTF8ToString(module._dref_version());

export const variants = Array.from({ length: module._dref_num_variants() }, (_, v) => module.UTF8ToString(module._dref_variant_name(v)));

// The variant that has this name, or another name for it, or undefined
export function findVariant(name) {
    const pointer = module.stringToNewUTF8(name);
    const variant = module._dref_find_variant(pointer);
    module._free(pointer);
    return variants[variant];
}

export class Game {
    #game;
    #variant;

    constructor(variant) {
        this.#variant = variants.indexOf(variant);
        this.#game = module._dref_create(this.#variant);
    }

    destroy() {
        module._dref_destroy(this.#game);
    }

    get width() {
        return module._dref_width(this.#variant);
    }

    get height() {
        return module._dref_height(this.#variant);
    }

    // false, and nothing changed, if it is not a legal position
    setFen(fen) {
        const pointer = module.stringToNewUTF8(fen);
        const set = module._dref_set_fen(this.#game, pointer);
        module._free(pointer);
        return set === 1;
    }

    get fen() {
        return text((buffer, size) => module._dref_fen(this.#game, buffer, size));
    }

    // the squares in the order of their numbers: what stands there, and where it is with white at the bottom
    get squares() {
        const pieces = text((buffer, size) => module._dref_squares(this.#game, buffer, size)).slice(1);
        const at = module._malloc(8);
        const result = Array.from(pieces, (piece, i) => {
            module._dref_locate(this.#variant, i + 1, at, at + 4);
            return { number: i + 1, piece, column: module.HEAP32[at / 4], row: module.HEAP32[at / 4 + 1] };
        });
        module._free(at);
        return result;
    }

    // the legal moves in the notation of PDN
    get moves() {
        return Array.from({ length: module._dref_num_moves(this.#game) }, (_, move) =>
            text((buffer, size) => module._dref_move_text(this.#game, move, PDN, buffer, size)));
    }

    // the squares that it goes from and to
    ends(move) {
        return [module._dref_move_from(this.#game, move), module._dref_move_to(this.#game, move)];
    }

    make(move) {
        return module._dref_make(this.#game, move) === 1;
    }

    undo() {
        return module._dref_undo(this.#game) === 1;
    }

    // the lines of this many moves that start with this one, as a BigInt
    perft(move, depth, everyOrder) {
        return module._dref_perft(this.#game, move, depth, everyOrder ? 1 : 0);
    }
}
