# The referee protocol

`dref` is the referee as a program. A tournament manager starts it as it starts an engine, writes questions to its
standard input, and reads the answers from its standard output. It needs to know nothing of the game: which moves are
legal, what comes after them, and who has won are all in the answers. Nothing in the protocol is particular to draughts,
so a program for another game can speak it too.

```text
> referee
id name ludi-dref 0.3.0
id author Rein Halbersma
variant international normal
variant frisian
variant frisian-giveaway
(and the others)
refereeok
> variant frisian
board 10 10
tag GameType 40,W,10,10,N2,0
startpos W:B1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20:W31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50
> position startpos moves 32-28 19-23
position W:B1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,20,23:W28,31,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50
turn white
moves 28x19x23=28x19
result none
```

Questions and answers are lines of words with spaces in between. A line may end as it does on Windows or as it does
elsewhere. The referee speaks only when it is asked, and answers each question before it reads the next.

## Questions

| Question | Answer, line by line |
| :------- | :------------------- |
| `referee` | `id name` and `id author`, a line `variant NAME OTHER...` for each variant, with its other names if it has any, and `refereeok` |
| `variant NAME` | `board WIDTH HEIGHT`, a line `tag NAME VALUE` for each tag that the record of a game has, and `startpos FEN` |
| `position startpos` | `position FEN`, `turn white` or `turn black`, `moves` with the legal ones, and `result` |
| `position startpos moves MOVE...` | the same, after these moves |
| `position fen FEN moves MOVE...` | the same, from another position |
| `quit` | none: the program ends, as it does at the end of its input |

`variant` takes any name of a variant, comes before the first `position`, and stays until the next one. `position` has the whole game so far each
time, as in UCI, since a repetition or a count of moves may depend on it. Nothing else is remembered, so one process can
serve any number of games of a variant.

A FEN is whatever the game needs. In another game than draughts it may be several words, up to `moves` or the end of the
line.

The last line of each answer starts with `refereeok`, `startpos` or `result`, or with one of these, which are the whole
answer and change nothing:

- `illegal MOVE`: this move, the first of its kind in the question, is not legal where it is played.
- `error TEXT`: the question makes no sense, or the variant or the position does not exist.

A caller leaves out a line that it does not know.

## Moves

`moves` has every legal move of the side to move. A move has up to two notations, with `=` in between: first the one
that engines use, and then the one for the record of a game. Where there is no `=`, they are the same. For draughts the
first is that of Hub, such as `28x19x23`, and the second that of PDN, such as `28x19` or `c3-d4`.

A question may have either of them. So a caller checks the move of an engine, or one from a file of openings, by looking
for it among these words.

## Results

`result none` means that the game goes on. Otherwise the line has `white`, `black` or `draw`, and then the reason in words,
such as `result white no moves left` or `result draw 3-fold repetition`. There may be legal moves left after a draw.

White is the side with the white men, whichever side begins: `turn` says that for each position.
