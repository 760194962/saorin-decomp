# saorin-decomp

《さおりんといっしょ!!》（Leaf，1996 Fan Disc）的还原与 Nintendo Switch 移植。先逐字节匹配反编译 `SAORIN.EXE`
（主程序和小游戏），再把还原出的 C 源码移植过去；`LVNSX.EXE`（附赠的短篇，窗口标题的全名是「Leaf Visual Novel Series Vol.3x 「痕」－番外編－」）同样从反编译的源码移植。仓库里没有游戏文件和编译器。

`SAORIN.EXE`：363,008 字节，SHA-1 `67ffe3db5bfa5a286c53f17fe598e191ca28e473`，1996-11-05，Visual C++ 4.1 的 **Debug 版**（`/Od`，增量链接）。

| 部分 | 状态 |
|---|---|
| `SAORIN.EXE` 还原 | 356 个函数全部逐字节匹配 |
| `SAORIN.EXE` 移植 | Linux 上片头、标题、各级菜单、说明书、生ハムレース、神经衰弱、音乐音效、存钱都跑通；奖励图没有测试；Switch 没上过真机 |
| `LVNSX.EXE` 移植 | Linux 上片头、标题、对话、回想、设置、音乐音效都正常，剧本自动跑到制作名单并回到标题；Switch 没上过真机 |
| `LVNSX.EXE` 反编译 | 进行中：194 个函数都已写出，193 个已匹配，见 `lvnsx/README.md` |

## 移植

`tools/port.py` 把 `match/` 翻成能在 64 位机器上编译的 C：原版把指针存在 `int` 里、把相邻的局部变量当结构体用，
所以翻译后的程序跑在一块 32 位的内存里，布局和原来的 exe 一样。生成的代码不提交，每次构建时重做。
`port/` 是它需要的那部分 Windows（来自 WHITE ALBUM 和 Leaf Fight 97 的移植），以及声音、字体、手柄。

Linux（装 `python3-pycparser` 和 SDL2）：
```
python3 tools/port.py build/gen
gcc -O2 -w -fsigned-char -fwrapv -fno-strict-aliasing -Iport -Ibuild/gen $(sdl2-config --cflags) \
  port/*.c build/gen/*.c -o build/saorin $(sdl2-config --libs) -lm
build/saorin --dir <游戏文件夹> --save <存档文件夹>
```
`LVNSX.EXE`（95,744 字节，SHA-1 `3c6ab01c5aefe17adf9380997b0377617fc01791`，1996-10-28）从 `lvnsx/match/` 的源码编，
用的是同一个 `port/`：
```
python3 tools/port.py --lvnsx build/genx      # 还要 gcc，当预处理器用
gcc -DLVNSX -DLVNSX_SRC -O2 -w -fsigned-char -fwrapv -fno-strict-aliasing -Iport -Ibuild/genx $(sdl2-config --cflags) \
  port/*.c build/genx/*.c -o build/lvnsx $(sdl2-config --libs) -lm
```
还有 1 个函数（`save_read`）没和原版逐字节对上，所以留着逐条指令翻译的 `lvnsx/exe.c` 作对照；两版逐帧比过，结果见 `lvnsx/README.md`：
```
sh tools/lvnsx.sh LVNSX.EXE        # 重新生成 lvnsx/（要没打过补丁的原版，pip install capstone pefile）
gcc -DLVNSX -O2 -w -fsigned-char -fwrapv -fno-strict-aliasing -Iport $(sdl2-config --cflags) \
  port/*.c lvnsx/exe.c -o build/lvnsx-exe $(sdl2-config --libs) -lm
```
最省事的办法是 Actions 产物里的 **`saorin-packer`**：解开后用浏览器打开 `saorin-packer.html`，拖入游戏文件夹（或光盘镜像），
就得到可以直接解压到 SD 卡的压缩包，两个程序都在里面，图标取自你自己的 exe。文件不上传，断网也能用。
页面的源码是 `web/index.html`，`tools/packer.py` 把编译好的两个 NRO 放进去。

自己编译：`make -f Makefile.switch`，再加 `PROGRAM=lvnsx` 做第二个（加 `LVNSX_FROM=exe` 则用翻译版），或直接用 GitHub Actions 的产物（两个都在里面）。

全部放进 `sdmc:/switch/saorin-nx/`：`saorin-nx.nro`、`lvnsx-nx.nro`、`SAORIN.EXE`、`LVNSX.EXE`（打过 `_inmm.dll` 音乐补丁的也能用）、全部 `.PAK`。
音乐放在其中的 `music/`，名为 `Track02.mp3` 或 `02 Track 2.mp3`；也可以改放整张光盘的 cue/bin。「音楽の部屋」的原声 CD 放在 `ost/`（见下）。存档和移植菜单的设置（`port.cfg`）写在 `save/`。
想换字体，把含日文的 `.ttc`/`.ttf`/`.otf`（如 `msgothic.ttc`）放在同一文件夹，在 ＋ 菜单的「フォント」里切换；没有就用系统自带的。
原版指定的字体是「ＦＡ ぽぽる」：放了它（按文件里的字体名认，文件名随意）就默认用它，其次是 `msgothic.ttc`、`font.ttc`、`font.ttf`；在菜单里选过的优先。

Homebrew Menu 只显示和文件夹同名的 `saorin-nx.nro`。它先出选择画面（`port/launcher.c`）：さおりんといっしょ!! 或「痕」－番外編－，←→ 选，
A 进入，B 退出，也可以点；图标取自游戏文件夹里的 exe。选后者时换成同一文件夹的 `lvnsx-nx.nro`；游戏里选「終了」回到选择画面。
没有 `lvnsx-nx.nro`、`LVNSX.EXE` 或 `MAXXDATA.PAK` 时不出选择画面，直接开始さおりん。在电脑上，`saorin` 旁边有 `lvnsx` 时也一样。

| Switch | 键盘 | |
|---|---|---|
| 十字键 | 方向键 | 选择 |
| A | Enter | 确定 |
| B | Backspace（LVNSX 是 Esc） | 取消；赛跑里是减一注；LVNSX 里打开游戏菜单 |
| 左摇杆、触屏 | 鼠标 | 指针；用摇杆时 A、B 是左右键 |
| ＋ 或 － | F1 | 原来窗口上的菜单：音效、音乐、字体、计分方式、重置持有金、奖励图、**结束小游戏**等；LVNSX 是**保存、读取**、音乐、音效、指针跟随选项、终了。两个程序都有曲和效果音的音量（←→ 调节） |

原版会弹出的确认框（退出、重置持有金等）在移植版里也会弹出：A 选定，B 取消，也可以点。原版菜单里只有「窗口恢复默认大小」没有做，
因为移植版是全屏的，换成了「画面の拡大」。「旧作紹介」里的「音楽の部屋」原本让人换上「雫・痕 オリジナルサウンドトラック」（LFCD-0003）来听它的第 1–46 轨。Switch 没有光驱，把这张 CD 放进 `ost/`：
cue 加 bin/img、wav 或 FLAC，或者各轨的 FLAC、mp3（文件名以轨号开头，如 `Track01.flac`、`01 - Opening.flac`），都要 44.1 kHz；进入时自动换成这张；没有就播放本作的音乐。
片头 logo 原版靠当年机器慢才接近音乐的长度，移植版让它停到第 2 轨放完，按键可以跳过。

LVNSX 约 1.5 万字。开头的《雫》标题画面和教室是剧情的一部分：主角正在玩《雫》。
原版没有存档：程序里有写档、读档的函数，但剧本和菜单都没有用到。移植版在 ＋ 菜单里加了「保存」「読み込み」，共 10 个位置
（`save/MAXX_01.SAV`–`MAXX_10.SAV`，用程序自己的格式）。存的是当前这段文字开头的状态，读取走原版「1つ前の選択肢に戻る」的那条路，
标题画面和游戏中都能读；片头和制作名单里不能存、不能读（`port/lvnsx_save.c`）。

和原版不同的一处：原版鼠标不在选项上时方向键会失灵（神经衰弱里尤其明显），移植版没在用指针时忽略鼠标位置
（`port.py` 的 `without_a_mouse`）。

## 还原

| | 函数 | 字节 |
|---|---|---|
| 已匹配 | 356 | 132,939 |

游戏自己的代码（0x401DC0–0x42ACCF）就是这 356 个函数，中间没有空隙。`match/` 按原来的分文件方式放成
49 个源文件（`sound.c`、`race_run.c`、`card_draw.c` ……），函数和全局变量都有名字，总表是 `symbols/names.txt`。
原程序里没有名字，都是我们按代码的作用起的。局部变量和参数还是 `a1`、`p` 这样的字母，结构体写成「数组加间隔」
（如 `g_pic_x[p * 9]`），原来就是内联汇编的部分写成 `__asm`。

```
pip install capstone pefile
python tools/match.py --vc <MSVC410> --exe SAORIN.EXE            # 编译 match/ 并比较；-d <函数|all> 看差异
python tools/draft.py --vc <MSVC410> --exe SAORIN.EXE 40A7F9     # 从反汇编起草 C；--keep 只把匹配的写到 src/auto/
python tools/order.py 草稿.c                                      # 调整声明顺序，使操作数次序与原版一致
python tools/rename.py                                           # 改了 symbols/names.txt 之后，把新名字写进源码
python tools/merge.py pic                                        # 把 src/auto/ 的单个函数并进 match/pic.c
python tools/asm.py   --exe SAORIN.EXE --todo                    # 没写的函数
python tools/asm.py   --exe SAORIN.EXE 40A7F9                    # 带名字的反汇编
```
Linux 还需要 `objdump` 和 [wibo](https://github.com/decompals/wibo)，并设 `WIBO=<路径>`；`order.py`、`merge.py` 只从环境变量
`WIBO`、`MSVC410`、`SAORIN_EXE` 读路径。wibo 的编译（ddca376）：装 `gcc-multilib g++-multilib` 和 `pip install libclang==18.1.1`，
cmake 参数 `-G Ninja -DCMAKE_{C,CXX,ASM}_FLAGS=-m32 -DWIBO_ENABLE_LTO=OFF -DWIBO_ENABLE_FIXTURE_TESTS=OFF -DBUILD_TESTING=OFF
-DLIBCLANG_LIBRARY=<site-packages>/clang/native/libclang.so`；`WIBO_ENABLE_WINE_DLLS` 要保持 ON，否则 `cl.exe` 报缺 `MSVCRT40.dll`；
`ld` 不认 `--image-base` 时，把 `CMakeLists.txt` 里的它改成 `-Wl,-Ttext-segment=0x70000000`。
编译器：`git clone https://github.com/archaic-msvc/msvc410`。
