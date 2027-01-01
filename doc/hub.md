# Draughts engines over Hub

This page is for the author of an engine that already speaks CheckerBoard's interface, or none at all, and that wants to
play tournaments. An engine that speaks the [Hub protocol](https://github.com/rhalbersma/hub/blob/master/protocol.txt),
version 2, plays under Cute Chess on every platform, without a bridge. Hub was written for 10x10. This is what we add
to it for the other variants, and it is all there is to add.

## The variants

An engine lists the variants that it plays, as a Hub engine on 10x10 does, and gets the one to play before `init`:

```text
param name=variant value=checkers type=enum values="checkers italian"
```

| Variant | In Hub | First to move | Square 1 | Square 2 | Last square |
| :------ | :----- | :------------ | :------- | :------- | :---------- |
| International | `normal` | White | b10 | d10 | 50: i1 |
| Killer | `killer` | White | b10 | d10 | 50: i1 |
| Frisian | `frisian` | White | b10 | d10 | 50: i1 |
| Frysk! | `frysk` | White | b10 | d10 | 50: i1 |
| Checkers | `checkers` | Black | b8 | d8 | 32: g1 |
| Pool checkers | `pool` | Black | b8 | d8 | 32: g1 |
| Italian | `italian` | White | a8 | c8 | 32: h1 |
| Spanish, Portuguese | `spanish` | White | h1 | f1 | 32: a8 |
| Russian | `russian` | White | b8 | d8 | 32: g1 |
| Brazilian | `brazilian` | White | b8 | d8 | 32: g1 |
| Czech | `czech` | White | b8 | d8 | 32: g1 |
| Thai | `thai` | White | b8 | d8 | 32: g1 |

Each of them has two more goals, for which its name gets `-giveaway`, where you win by losing your pieces, or
`-breakthrough`, where the first king wins: `russian-giveaway`, `pool-breakthrough`. Four have a shorter name in Hub:

| Variant | In Hub |
| :------ | :----- |
| International giveaway | `losing` |
| International breakthrough | `bt` |
| Checkers giveaway, or suicide checkers | `suicide` |
| Checkers breakthrough, or Kingscourt | `kingscourt` |

The columns a to h and the rows 1 to 8 are those of chess: a1 is at White's lower left. Black is the side with the dark
men, which other texts on checkers call red.

## Positions and moves

A position is a letter for the side to move, and then one for each square from 1 on: `w` or `b` for a man, `W` or `B`
for a king, and `e` for an empty square. So it is 33 characters long on 8x8. This is the start of a game of checkers:

```text
pos pos=Bbbbbbbbbbbbbeeeeeeeewwwwwwwwwwww
```

After the position there may be the moves that were made since the last capture or move of a man, with which an engine
can see a repetition:

```text
pos pos=BBeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeW moves="1-6 32-28"
```

A move is `11-15`, and a capture is `14x23x18`: where the piece starts, where it ends, and then the squares that it
captures, in any order. Squares are numbers, in the variants too that write their games with letters, such as Russian.

## An example

The lines that Cute Chess sends are marked with `>`, and those of the engine with `<`:

```text
> hub
< id name=MyEngine version=1.0 author="Its Author" country=NL
< param name=variant value=checkers type=enum values="checkers italian"
< param name=hash value=64 type=int min=1 max=4096
< wait
> set-param name=variant value=checkers
> init
< ready
> new-game
> pos pos=Bbbbbbbbbbbbbeeeeeeeewwwwwwwwwwww
> level time=60.000 inc=0.600
> go think
< info depth=12 score=0.04 time=0.310 nodes=812345 pv="11-15 23-19"
< done move=11-15
> quit
```

Times are in seconds, and `score` is in men, seen from the engine's side.

## From CheckerBoard to Hub

In the `engines.json` of Cute Chess two lines change for an engine that gets Hub of its own, and no more:

```json
{"name": "MyEngine", "protocol": "cb",  "command": "C:/CheckerBoard/engines/MyEngine64.dll"}
{"name": "MyEngine", "protocol": "hub", "command": "C:/MyEngine/MyEngine.exe"}
```

Engines of both kinds can play in one tournament, as each has a protocol of its own.

`dref_find_move` reads both notations of a move, and `dref_hub_position` writes the line above, so that an author can
compare an engine's legal moves and positions with those of the referee.
