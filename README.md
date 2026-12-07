# Weirdle

**Wordle, but the word can be 3 to 10 letters long and the dictionary has 191,329 words.**

![Three finished Weirdle boards: a 5-letter word solved in 4 guesses, a 7-letter word in 4, and a 10-letter word in 3](images/hero.png)

A Wordle clone with a twist, written in C++ with SFML. We made it while Wordle was blowing up and wanted one with more to it: you pick the word length, and the answer can be any of 191,329 words, including plenty you've never heard of (and a few that are barely words).

<table>
  <tr>
    <td><img src="images/demo.gif" height="240" alt="A 5-letter round: CRANE, LOUIS and PULKS narrow it down, then BUHLS turns all green"></td>
    <td><img src="images/picker.png" height="240" alt="Start screen: WEIRDLE title, SELECT WORD LENGTH, and red arrows around the number 7"></td>
    <td><img src="images/lose.png" height="240" alt="Loss screen: WORD WAS DZO, PLAY AGAIN? (SPACE)"></td>
  </tr>
  <tr>
    <td>A 5-letter round</td>
    <td>Pick 3 to 10 letters</td>
    <td>Out of guesses</td>
  </tr>
</table>

## How it works

On launch the game reads `assets/words.txt` into one bucket per word length. Pick a length and it draws a random answer from that bucket; every guess has to be in the same bucket. You get one more guess than the word has letters.

Scoring is two passes, so repeated letters color correctly: exact matches go green first and are used up, then leftover letters go yellow only if an unused copy is still in the answer. The on-screen keyboard keeps the best color each letter has earned.

| Length | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|---|---|---|---|---|---|---|---|---|
| Words | 1,292 | 5,454 | 12,478 | 22,157 | 33,531 | 40,161 | 40,727 | 35,529 |

## Run it

**Play (Windows, 64-bit):** clone or download the repo, then double-click `Weirdle.exe` in the root folder. It loads its files from `assets/`, so keep it next to that folder.

> If Windows says `VCRUNTIME140.dll` or `MSVCP140.dll` is missing, install the [Microsoft Visual C++ Redistributable (x64)](https://aka.ms/vs/17/release/vc_redist.x64.exe). Windows may also warn that the exe is unrecognized, since it isn't signed.

**Build:** needs Visual Studio 2022 with the **Desktop development with C++** workload. SFML 2.5.1 is already in `vendor/SFML`, so there's nothing else to install.

1. Open `Weirdle.sln`.
2. Pick **Release | x64** and build. The exe lands in `build\Release\` with a copy of `assets\` next to it, so you can run it from there or with F5.

Or from a Developer Command Prompt:

```
msbuild Weirdle.sln -p:Configuration=Release -p:Platform=x64
```

**Debug** works the same way, in `build\Debug\`. Building never touches the `Weirdle.exe` in the repo root; that's a committed copy of a Release build.

## Using it

| Key | Does |
|---|---|
| ← → | Pick the word length |
| Enter | Start, or submit a guess |
| A–Z | Type a letter |
| Backspace | Delete a letter |
| Space | Play again after a round |

Green means right letter, right spot. Yellow means it's in the word somewhere else. Gray means it's not in the word.

<img src="images/invalid.png" width="360" alt="A 6-letter board with QWZXJK typed in the second row, outlined in red">
<br>
*Not in the word list: the row turns red until you press Backspace.*

## Known limits

- Windows only. The code is plain C++ and SFML, but the project, prebuilt exe and bundled libraries are Windows x64.
- If a file in `assets/` is missing, the game quits or draws nothing instead of showing an error.
- Keyboard only. No mouse input on the on-screen keyboard, no stats or streaks.
- There's a 2-second pause after the last guess before the results screen.

## Repo

```
assets/        word list, font, tile sheet, length arrows
src/           game code
  data/        loads the word list
  game/        main loop, screens, input
  keyboard/    on-screen keyboard
  resource/    loads the font and images
  tile/        board, guess checking, coloring
vendor/        SFML 2.5.1 headers, libs and debug DLLs
images/        README pictures
Weirdle.exe    prebuilt Release build
Weirdle.sln    Visual Studio solution
```

**Changes since the original:** the project now builds anywhere with relative paths and a bundled SFML, with no console window. Bug fixes are marked `// FIX:` in the code:

- no more "Not Responding" freezes, and the close button works on every screen
- held keys don't repeat
- keys typed in other windows are ignored
- play again no longer nests a new game inside the old one

Names were cleaned up and the code was run through clang-format. A stray line of placeholder text was removed from the word list.

## Credits

Written by Theo Lee and Luke Rogez before AI coding tools. I later used Claude to get it building again, fix the bugs above, tidy names and formatting, and write these docs.

- [SFML 2.5.1](https://www.sfml-dev.org/) by Laurent Gomila and contributors, zlib license (`vendor/SFML/license.md`).
- [Comfortaa](https://github.com/alexeiva/comfortaa) font by the Comfortaa Project Authors, SIL Open Font License 1.1 (`assets/OFL.txt`).
- The word list was put together by hand from online word lists, one length at a time. The tile sheet and arrow images are ours.

## License

MIT, see [LICENSE](LICENSE). SFML and Comfortaa keep their own licenses.
