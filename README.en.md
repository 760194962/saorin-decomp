# saorin-decomp

[中文](README.md) | English

A matching decompilation of **さおりんといっしょ!!** (*Saorin to Issho!!*, Leaf's 1996 fan disc) and a port of it to the
Nintendo Switch. `SAORIN.EXE` (the main program and the minigames) was decompiled to C that compiles to the same bytes,
and the port is built from that C. `LVNSX.EXE`, the short story on the same disc (its window title is
"Leaf Visual Novel Series Vol.3x 「痕」－番外編－", a *Kizuato* side story), was decompiled and ported the same way.
There are no game files and no compiler in this repository.

**Switch packer page: <https://760194962.github.io/saorin-decomp/>** (in Chinese; you need your own copy of the game;
files are processed on your computer and never uploaded)

`SAORIN.EXE`: 363,008 bytes, SHA-1 `67ffe3db5bfa5a286c53f17fe598e191ca28e473`, 1996-11-05, a **debug build** by
Visual C++ 4.1 (`/Od`, incremental linking).

| Part | Status |
|---|---|
| `SAORIN.EXE` decompilation | all 356 functions match byte for byte, and the whole exe linked from the sources is identical to the original (`tools/build.py`) |
| `SAORIN.EXE` port | on Linux: opening, title, all menus, manual, the ham race (生ハムレース), the memory card game (神経衰弱), music, sound effects and saving the money all work; the bonus pictures are untested |
| `LVNSX.EXE` port | on Linux: opening, title, dialogue, backlog, settings, music and sound effects work; the script was run automatically to the staff roll and back to the title |
| `LVNSX.EXE` decompilation | all 194 functions match byte for byte, and the whole exe linked from the sources is identical to the original, see `lvnsx/README.md` (in Chinese) |

## The port

`tools/port.py` turns `match/` into C that compiles on 64-bit machines. The original keeps pointers in `int`s and treats
neighbouring local variables as structures, so the translated program runs inside a 32-bit block of memory laid out as in
the original exe. The generated code is not committed; every build makes it again. `port/` is the part of Windows it needs
(taken from the WHITE ALBUM and Leaf Fight 97 ports), plus sound, fonts and the controller.

Linux (install `python3-pycparser` and SDL2):
```
python3 tools/port.py build/gen
gcc -O2 -w -fsigned-char -fwrapv -fno-strict-aliasing -Iport -Ibuild/gen $(sdl2-config --cflags) \
  port/*.c build/gen/*.c -o build/saorin $(sdl2-config --libs) -lm
build/saorin --dir <game folder> --save <save folder>
```
`LVNSX.EXE` (95,744 bytes, SHA-1 `3c6ab01c5aefe17adf9380997b0377617fc01791`, 1996-10-28) is built from `lvnsx/match/`
with the same `port/`:
```
python3 tools/port.py --lvnsx build/genx      # also needs gcc, as the preprocessor
gcc -DLVNSX -DLVNSX_SRC -O2 -w -fsigned-char -fwrapv -fno-strict-aliasing -Iport -Ibuild/genx $(sdl2-config --cflags) \
  port/*.c build/genx/*.c -o build/lvnsx $(sdl2-config --libs) -lm
```
`lvnsx/exe.c`, an instruction-by-instruction translation of the exe, is kept for comparison. The two versions were compared
frame by frame; the results are in `lvnsx/README.md`:
```
sh tools/lvnsx.sh LVNSX.EXE        # regenerates lvnsx/exe.c (needs the unpatched original; pip install capstone pefile)
gcc -DLVNSX -O2 -w -fsigned-char -fwrapv -fno-strict-aliasing -Iport $(sdl2-config --cflags) \
  port/*.c lvnsx/exe.c -o build/lvnsx-exe $(sdl2-config --libs) -lm
```

### Installing on the Switch

The easiest way is the [packer page](https://760194962.github.io/saorin-decomp/): drop in the game folder (or a disc image)
and you get a zip to extract onto the SD card, with both programs in it and icons taken from your own exe files. Nothing is
uploaded, and once loaded the page works offline. The `saorin-packer` artifact in Actions is the same page as a single file
you can keep. Its source is `web/index.html`; `tools/packer.py` puts the two built NROs into it, and every push to `main`
updates the page.

To make the folder for the SD card on a computer with the same page, without opening a browser window (needs Chrome or Edge,
and Node.js):

```
node tools/pack_local.js dist/saorin-packer.html <game folder> dist [--ost <folder of the soundtrack CD>]
```

The result is `dist/switch/saorin-nx/`; copy it into `switch/` on the SD card. Where the game folder has a `.org` beside an
`.EXE` (the original the `_inmm` patch leaves behind), the original is used, and the games' own `.INI` files (their saves) are
left out. `dist/` is not part of the repository; the single-file page is kept there too.

To build it yourself: `make -f Makefile.switch`, then again with `PROGRAM=lvnsx` for the second program (add
`LVNSX_FROM=exe` for the translated version). The GitHub Actions artifacts contain both.

Everything goes into `sdmc:/switch/saorin-nx/`: `saorin-nx.nro`, `lvnsx-nx.nro`, `SAORIN.EXE`, `LVNSX.EXE` (copies with the
`_inmm.dll` music patch work too) and all the `.PAK` files.

- **Music** goes into `music/`, named `Track02.mp3` or `02 Track 2.mp3`; a cue/bin image of the whole disc also works.
  The original soundtrack CD for the music room (音楽の部屋) goes into `ost/` (see below).
- **Saves and settings** are written to `save/`: `port.cfg` for Saorin, `lvnsx.cfg` for the side story (values already in
  `port.cfg` are carried over on the first start), and `lvnsx_seen.dat` for the text already read.
- **Fonts**: put a `.ttc`/`.ttf`/`.otf` with Japanese characters (such as `msgothic.ttc`) into the same folder and choose it
  under 「フォント」 in the ＋ menu; without one the system font is used. The font the original asks for is 「ＦＡ ぽぽる」:
  if present (recognised by the font name inside the file, whatever the file is called) it is the default, followed by
  `msgothic.ttc`, `font.ttc` and `font.ttf`. A font chosen in the menu comes first.

The Homebrew Menu only shows `saorin-nx.nro`, which has the same name as the folder. It opens a selection screen
(`port/launcher.c`) with さおりんといっしょ!! and 「痕」－番外編－: ←→ to choose, A to start, B to quit, or tap. The icons come
from the exe files in the game folder. Choosing the side story starts `lvnsx-nx.nro` from the same folder, and 「終了」 in
either game returns to the selection screen. If `lvnsx-nx.nro`, `LVNSX.EXE` or `MAXXDATA.PAK` is missing, the selection screen
is skipped and Saorin starts directly. On a computer the same happens when `lvnsx` is next to `saorin`.

### Controls

さおりんといっしょ!!:

| Switch | Keyboard | |
|---|---|---|
| D-pad, left stick | Arrow keys | Choose |
| A | Enter | Confirm |
| B | Backspace | Cancel; takes back one bet in the race |
| Y | Y | Poke your opponent in the memory card game (the original only lets you click her with the mouse; this button is an addition of the port) |
| Touch | Mouse | Click; the original has no pointer picture of its own, so none is shown on the Switch |
| ＋ | F1 | What used to be the window's menu: sound effects, music, font, scoring, resetting the money, bonus pictures, **ending a minigame** and so on, plus music and effect volume (←→) |

「痕」－番外編－ (`port/lvnsx_menu.c`, `port/lvnsx_play.c`; everything except the directions and ＋ can be remapped under
「ボタンの設定」 in the ＋ menu):

| Switch | Keyboard | |
|---|---|---|
| D-pad, stick | Arrow keys | Choose; the left stick can be made a pointer on the button page |
| A | Enter | Confirm; next text |
| B | X; Space hides the text, Esc is the right button | Cancel in menus; hide the text in the story |
| Y | Esc | Game menu (the original's right click) |
| X | B | Open the backlog (シナリオ回想) directly; X or B leaves it (A does nothing there unless the pointer is showing: then it is a click and turns the page, as in the original). In the save and load lists: manage the slot |
| L | A | Auto-read; stops at choices and menus |
| Hold ZR | Hold Ctrl | Fast-forward |
| R | Tab | Toggle fast-forward; stops at unread text (can be set to skip everything), choices and menus, or at any other button |
| ＋ | F1 | Settings: volume, auto-read, fast-forward, screen, language (Japanese, English), save, load, buttons |
| Touch | Mouse | Click; a two-finger tap is the right button |

### Differences from the original

- The confirmation boxes of the original (quit, reset the money and so on) appear in the port too: A selects, B cancels, or tap.
  Of the original menus only "restore the default window size" is missing, because the port is full screen; 「画面の拡大」 (screen
  scaling) takes its place.
- The music room asks you to insert the CD 「雫・痕 オリジナルサウンドトラック」 (LFCD-0003) and plays its tracks 1–46. The Switch has no
  disc drive, so put that CD into `ost/`: a cue with bin/img, wav or FLAC, or one FLAC or mp3 per track with names starting with
  the track number (`Track01.flac`, `01 - Opening.flac`), all at 44.1 kHz. It is switched to when you enter the room; without it
  the game's own music plays.
- The opening logo only lasted about as long as its music because the machines of the day were slow. The port keeps it up until
  track 2 ends; any button skips it.
- With the mouse not on an option, the arrow keys stop working in the original (most noticeably in the memory card game). The port
  ignores the mouse position while the pointer is not in use (`without_a_mouse` in `port.py`).
- The side story is about 15,000 characters long. The *Shizuku* title screen and classroom at the start are part of the story: the
  main character is playing *Shizuku*.
- The side story had no saves: the program has functions to write and read them, but neither the script nor the menus use them.
  The port adds 「セーブ」 and 「ロード」 to the ＋ page, with 3 slots (`save/MAXX_01.SAV`–`MAXX_03.SAV`, in the program's own format),
  drawn as Kizuato draws its own slot screen and in its words (the side story's font holds every character of it).
  A save holds the state at the start of the current text. Loading takes the same path as the original's
  「1つ前の選択肢に戻る」 (back to the previous choice) and works on the title screen and in the story; neither works during the opening
  or the staff roll (`port/lvnsx_save.c`). In either screen B, or a tap beside the slots, goes back, and X on a used slot offers 「コピー」 (copy to another slot; the date goes
  with it) and 「削除」 (delete; the slot is then like one never used). The questions before saving over, loading, copying over
  and deleting are worded and placed as the program asks its own (「セーブします／よろしいですか？」) and start on 「いいえ」 (no),
  as the program's do.
- Also added to the side story: the settings page (drawn with the game's own font; 「％」 and 「／」, which it lacks, were drawn for the
  port, and English is in capitals because there are no lower-case letters); auto-read; two kinds of fast-forward (`g_skip`, which
  the program has but no menu offers, and 「見た文章は速く」); and skipping the Leaf logo with A, B or a tap. The port keeps its own
  record of the text already read, and a new game does not clear it. Volume replaces 「音楽演奏」 and 「ＰＣＭ演奏」 of the old settings
  dialog, and 「マウス移動」 stays on, the original's default. With none of this in use, pictures and sound are the same, frame by
  frame, as before it was added.

Pictures were also compared with the original exe (its window captured in 256 colours, clock and random numbers fixed on both sides,
in blocks of 20×20). Side story: opening to title, and about 60 seconds from the logo into the story; every captured picture was the
same. Saorin: the logo, title and race were all the same; the main menu and the memory card game differed only in when letters
appear, when eyes blink, and in the deals that follow from the opponent's random picks. No drawing errors were found. Not compared:
the side story's right-click menu, settings dialog and transitions, the bonus pictures, and sound.

## The decompilation

| | Functions | Bytes |
|---|---|---|
| Matching | 356 | 132,939 |

These 356 functions are all of the game's own code (0x401DC0–0x42ACCF), with no gaps. `match/` has them in 49 source files split as in
the original (`sound.c`, `race_run.c`, `card_draw.c` …). Functions and global variables have names, listed in `symbols/names.txt`;
the exe contains none, so they were chosen here from what the code does. Local variables and parameters are still letters such as
`a1` and `p`, structures are written as arrays with a stride (`g_pic_x[p * 9]`), and what was inline assembly is `__asm`.

```
pip install capstone pefile
python tools/match.py --vc <MSVC410> --exe SAORIN.EXE            # compile match/ and compare; -d <function|all> shows differences
python tools/draft.py --vc <MSVC410> --exe SAORIN.EXE 40A7F9     # draft C from the disassembly; --keep writes only matches to src/auto/
python tools/order.py draft.c                                    # reorder declarations until the operand order is the original's
python tools/rename.py                                           # after editing symbols/names.txt, write the new names into the source
python tools/merge.py pic                                        # merge single functions from src/auto/ into match/pic.c
python tools/asm.py   --exe SAORIN.EXE --todo                    # functions not written yet
python tools/asm.py   --exe SAORIN.EXE 40A7F9                    # disassembly with names
```
The compiler: `git clone https://github.com/archaic-msvc/msvc410`.

### Linking the whole exe again

```
python tools/build.py --vc <MSVC410> --exe SAORIN.EXE            # about 10 seconds, prints "identical"
```
`tools/build.py` compiles `match/*.c` and `link/data.c`, builds `link/app.rc` with `RC.EXE`, and links with the `LINK.EXE`
of 4.1 the way the makers did (incrementally, with debugging information). All 363,008 bytes are the same.

- `link/data.c`: the tables and texts with a value and the variables without one, in the order of the exe, each with its
  address; the strings written inside functions come from `match/`. A `// PIECE` is what one source file of the makers
  brought along: incremental linking leaves a fifth of its size free behind each, so the sizes decide where the pieces
  stand, and the script checks that.
- `link/app.rc`, `link/images.txt`: the three menus, the font dialog and the icon.
- The layout of an incremental link: a table of jumps at the start of the code, a quarter of its size free behind the code
  of every source file, the import libraries and the C library last. `printf_arg`, `printf_int`, `printf_str` and
  `str_width` have no jump in the original, so they are `static`.
- Read from the original at build time, and so **not recovered**: the address of every string and variable (the linker
  orders them by the makers' names, which are unknown); the order of the jumps and the order and numbers of the imports;
  the two times (the header's is 26 minutes later than the debugging information's: the last link was an incremental one)
  and the path of the `.pdb`.
- The variables shared by several files lie among the C library's own; the script only reserves their total length and
  writes each address as in the original.

Linux also needs `objdump` and [wibo](https://github.com/decompals/wibo), with `WIBO=<path>` set; `order.py` and `merge.py` read their
paths only from the environment variables `WIBO`, `MSVC410` and `SAORIN_EXE`. To build wibo (ddca376), install
`gcc-multilib g++-multilib` and `pip install libclang==18.1.1`, and give cmake `-G Ninja -DCMAKE_{C,CXX,ASM}_FLAGS=-m32
-DWIBO_ENABLE_LTO=OFF -DWIBO_ENABLE_FIXTURE_TESTS=OFF -DBUILD_TESTING=OFF
-DLIBCLANG_LIBRARY=<site-packages>/clang/native/libclang.so`. Leave `WIBO_ENABLE_WINE_DLLS` on, or `cl.exe` reports that
`MSVCRT40.dll` is missing. If `ld` does not know `--image-base`, change it in `CMakeLists.txt` to
`-Wl,-Ttext-segment=0x70000000`.
