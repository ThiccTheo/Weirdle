# Weirdle

[![License: MIT](https://img.shields.io/badge/License-MIT-green)](LICENSE)
![C++14](https://img.shields.io/badge/C%2B%2B-14-00599C)
![SFML 2.5.1](https://img.shields.io/badge/SFML-2.5.1-8CC445)
![Visual Studio 2022](https://img.shields.io/badge/Visual_Studio-2022-5C2D91)
![Platform: Windows x64](https://img.shields.io/badge/Platform-Windows_x64-0078D4)

**Wordle, but the word can be 3 to 10 letters long and the word list has 190,704 words.**

![Three solved Weirdle boards: a 5-letter word in 4 guesses, a 7-letter word in 4, and a 10-letter word in 3](images/hero.png)

Weirdle is a Wordle clone written in C++ with SFML, a graphics and window library. We made it while Wordle was blowing up and wanted one with more to it. You pick the word length, and answers come from the same huge list that guesses are checked against, so expect plenty of words you've never heard of (and a few that are barely words).

<table>
  <tr>
    <td><img src="images/demo.gif" height="240" alt="A 5-letter round: CRANE, LOUIS and PULKS narrow it down, then BUHLS turns all green"></td>
    <td><img src="images/picker.png" height="240" alt="Start screen: WEIRDLE title, SELECT WORD LENGTH (ARROW KEYS), and red arrows on either side of the number 7"></td>
    <td><img src="images/lose.png" height="240" alt="Loss screen: WORD WAS DZO, PLAY AGAIN? (SPACE)"></td>
  </tr>
  <tr>
    <td>A 5-letter round</td>
    <td>Picking a length from 3 to 10</td>
    <td>Out of guesses</td>
  </tr>
</table>

## Play

You need 64-bit Windows.

1. Clone this repository, or choose **Code → Download ZIP** and extract it.
2. Double-click `Weirdle.exe` in the root folder. Keep it next to `assets/`, which it loads its files from.

> [!NOTE]
> - If Windows says `MSVCP140.dll`, `VCRUNTIME140.dll` or `VCRUNTIME140_1.dll` is missing, install the [Microsoft Visual C++ Redistributable (x64)](https://aka.ms/vc14/vc_redist.x64.exe).
> - Windows may warn that the app is unrecognized, because it isn't signed. To run it anyway, click **More info → Run anyway**.

## How to play

Guess the hidden word. You get one more guess than the word has letters, so a 5-letter word gives you 6. After each guess, the tiles change color:

| Color | Meaning |
|---|---|
| Green | Right letter, right spot |
| Yellow | In the word, but in a different spot |
| Gray | Not in the word, or every copy of it is already accounted for |

| Key | Action |
|---|---|
| <kbd>←</kbd> <kbd>→</kbd> | Change the word length |
| <kbd>Enter</kbd> | Start the round, or submit a guess |
| <kbd>A</kbd>–<kbd>Z</kbd> | Type a letter |
| <kbd>Backspace</kbd> | Delete a letter |
| <kbd>Space</kbd> | Play again after a round |

A guess has to be in the word list. If it isn't, the row is outlined in red until you press <kbd>Backspace</kbd>, and it doesn't use up a guess.

<img src="images/invalid.png" width="360" alt="A 6-letter board with QWZXJK typed in the second row, outlined in red">
<br>
<em>QWZXJK isn't in the word list.</em>

## Build from source

You need Visual Studio 2022 with the **Desktop development with C++** workload. SFML 2.5.1 is included in `vendor/SFML/`, so there's nothing else to install.

1. Open `Weirdle.sln`.
2. Select **Release** and **x64** in the toolbar.
3. Press <kbd>F5</kbd> to build and run.

Or build from a Developer Command Prompt in the root folder:

```bat
msbuild Weirdle.sln -p:Configuration=Release -p:Platform=x64
```

The result is `build\Release\Weirdle.exe`, with a copy of `assets/` next to it. Debug builds work the same way and go to `build\Debug\`. Neither one overwrites the prebuilt `Weirdle.exe` in the root folder.

## How it works

**Word list.** At launch, the game reads `assets/words.txt` and groups the words by length. When you pick a length, it draws a random answer from that group and checks every guess against the same group.

| Length | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|---|--:|--:|--:|--:|--:|--:|--:|--:|
| Words you can guess | 1,292 | 5,454 | 12,478 | 22,157 | 32,906 | 40,161 | 40,727 | 35,529 |
| Possible answers | 1,292 | 5,454 | 12,478 | 22,157 | 32,143 | 32,768 | 32,768 | 32,768 |

The two rows differ for longer words because of a [random number limit](#known-limitations).

**Coloring.** Each guess is scored in two passes so that repeated letters come out right. The first pass marks exact matches green and uses up those letters of the answer. The second marks a remaining letter yellow only if the answer still has an unused copy. For example, if the answer is CRANE and you guess EERIE, the last E turns green and the other two turn gray, because CRANE has only one E.

**On-screen keyboard.** Each key keeps the best color its letter has earned so far.

## Known limitations

- **Some long words are never the answer.** The game picks answers with `rand()`, which only goes up to 32,767 on Windows. In the 7- to 10-letter groups, words past that point in the alphabetical list can be guessed but never chosen. For example, no 9-letter answer comes after SLUICIEST.
- **Some answers are likelier than others.** The values from `rand()` don't divide evenly among the words, so roughly the first half of the 6-letter words come up twice as often as the rest, and roughly the first 60% of the 5-letter words come up 1.5 times as often. The list also contains 625 of the 7-letter words twice, which doubles their chances.
- **Windows only.** The project file, prebuilt game and bundled libraries are all for 64-bit Windows.
- **No error messages for missing files.** Without `words.txt` the game closes immediately, and without the font or images it runs with those parts missing.
- **Keyboard only.** You can't click the on-screen keyboard.
- **No stats or streaks.**
- **A 2-second freeze after each round.** The window doesn't respond until the result screen appears.

## Repository layout

```text
assets/        word list, font, tile sheet and arrow images
images/        README pictures
src/
  data/        loads the word list
  game/        startup, main loop, screens and key presses
  keyboard/    on-screen keyboard
  resource/    loads the font and images
  tile/        board, guess checking and coloring
vendor/        SFML 2.5.1 headers, libraries and debug DLLs
Weirdle.exe    prebuilt game (Release, x64)
Weirdle.sln    Visual Studio solution
```

## Credits

Weirdle was written by Theo Lee and Luke Rogez in 2022, before AI coding tools. In 2026, Theo used Claude to get it building again, fix bugs (marked `// FIX:` in the code), rename and reformat code, reorganize files, remove stray text from the word list, and write these docs.

The word list was put together by hand from online word lists, one length at a time. The tile sheet and arrow images are ours.

Weirdle is built on:

- [SFML 2.5.1](https://www.sfml-dev.org/) by Laurent Gomila and contributors, under the [zlib license](vendor/SFML/license.md).
- [FreeType](https://freetype.org/), which SFML uses to draw text. Portions of this software are copyright © 2014 The FreeType Project (https://freetype.org). All rights reserved.
- [Comfortaa](https://github.com/alexeiva/comfortaa) by Johan Aakerlund and the Comfortaa Project Authors, under the [SIL Open Font License 1.1](assets/OFL.txt).

## License

Weirdle is released under the [MIT License](LICENSE). SFML, FreeType and Comfortaa keep their own licenses.
