# LVNSX.EXE 的反编译

`LVNSX.EXE`（「痕」－番外編－，95,744 字节，SHA-1 `3c6ab01c5aefe17adf9380997b0377617fc01791`，1996-10-28）的逐字节匹配反编译。
要用没打过 `_inmm.dll` 补丁的原版。移植版从这里的源码编（见下「从源码运行」）；机器翻译的 `exe.c` 留作对照。

| | |
|---|---|
| 编译器 | Visual C++ 4.1（链接器 3.10），选项 `/O2 /Gy`；运行库用 4.1 的 `LIBC.LIB` 确认了 39 个函数，从 `0x410C80` 开始 |
| 游戏代码 | `0x401000`–`0x410C80`，约 195 个函数（边界自动识别），64,640 字节 |
| 已匹配 | 194 个，63,288 字节，全部 |
| 整个 exe | `tools/build.py` 用 4.1 的 `LINK.EXE` 重新链接，95,744 字节全部相同（SHA-1 一致），见下 |
| 还没开始 | 没有。`asm.py --todo` 里剩下的几项是跳转表和已写函数的后半段 |

引擎和《痕》本篇（`KIZUATO.EXE`，1996-07-18）最接近：按指令片段估计约 80% 的代码相同，和《雫》约 50%。
能借的源码来自 `lvns1-decomp`（《雫》）和 `lvns3-decomp`（To Heart），工具也是从 `lvns1-decomp` 拿来的。

```
pip install capstone pefile
python lvnsx/tools/match.py  --vc <MSVC410> --exe LVNSX.EXE                 # 全部重新编译并比较
python lvnsx/tools/match.py  --vc <MSVC410> --exe LVNSX.EXE -d 函数 lvnsx/match/x.c   # 看某个函数的差异
python lvnsx/tools/build.py  --vc <MSVC410> --exe LVNSX.EXE                 # 重新链接整个 exe 并比较
python lvnsx/tools/asm.py    --exe LVNSX.EXE --todo                        # 还没写的函数
python lvnsx/tools/asm.py    --exe LVNSX.EXE 40A340                        # 带名字的反汇编
python lvnsx/tools/vary.py   --vc <MSVC410> --exe LVNSX.EXE --ctx 40 lvnsx/match/x.c 函数   # 试不同个数的占位声明
python lvnsx/tools/symbols.py                                              # 把 // SYMBOL 行收进 symbols/*.csv
```

## 重新链接整个 exe

`tools/build.py` 编译 `match/*.c`、`data.c`，用 `RC.EXE` 编 `app.rc`，再用 4.1 的 `LINK.EXE` 和它自带的库链接，约 10 秒。

- `data.c`：代码用到的全部变量和表，按 exe 里的次序；函数里的字符串取自 `match/`。`t_…` 是没有代码引用的，多半是引擎从《痕》本篇带来的。
- `app.rc`、`images.txt`：菜单、对话框、图标和指针。小图标每行遮罩后面的 2 个字节是当年制作工具留下的，不显示，照抄。
- 运行时从原版读、因此**不能算已还原**的：字符串和各文件自己的变量放在哪个地址；编译时间；导入表的次序和 USER32、GDI32 的编号。
  编号和本机 4.1、4.2、5.0、6.0 的库都不同，推测原作用的是函数更多的库（日文版），没有证实。
- 函数在 exe 里的次序用 `/ORDER` 按 `// FUNCTION` 的地址排：`match/` 的分文件方式和原作不同。
- `.reloc` 段头里的长度比实际内容多 44 字节。链接器把没人调用的函数丢掉之前，先给其中每处地址引用算 2 字节（试过）；
  所以原作还有没用到的函数，共 22 处引用。内容找不回来，`build.py` 里放了一个引用数相同的占位函数。

## 接着做要知道的

- 写法经验见 `lvns1-decomp` 的 `CLAUDE.md` 和 `lvns3-decomp/match/README.md`，大部分照样适用。
- 和 4.0 不同的一点：比较两个操作数时先读哪个，不看源码写法，看声明的先后（和 `SAORIN.EXE` 一样）。只差 `cmp a,b` / `cmp b,a` 时，
  调声明顺序或用 `hunt.py`，不要改逻辑。
- 从别的文件里拿掉前面的函数会改变后面函数的寄存器分配；`vary.py --ctx` 会在函数前补 `extern int ctx_…` 占位。
- 存档结构 `g_state` 在 `0x4193C0`，4206 字节（`match/state.h`），`0x41A440` 是同布局的副本。成员名沿用《雫》的，位置不同；
  《雫》源码里独立声明的 `g_scn_no`、`g_chr_r` 之类要改成 `g_state` 的成员。
- 只差寄存器或操作数顺序时：`hunt.py --vc … --exe … match/x.c 函数 -t 90 -o match/函数.c` 会打乱声明顺序去试，成功就把这个函数
  单独写进新文件（再从原文件里删掉它）。这样对上的函数各占一个文件，所以 `match/` 里有不少单函数文件。
- 给文件加原型的参数名也会移动后面的符号（`fade_out(int speed)` 和 `fade_out(int)` 结果不同），改已对上的文件后要重跑。
- 全局变量是数组元素或结构体成员时，编译器不会把它留在寄存器里，每次用都重新读内存。看到同一个全局变量在几句之内被读了两次，
  就把它声明成数组（例：`g_bg_image[1]`）。
- 和《雫》不一样的地方（已确认的）：`menu_run` 多一个参数（7 个）；`fade_out`、`pal_dim_in` 带速度参数；每个站位多一个 `chr2_*`，
  是三个角色的绘制次序；`effect_no`（画面效果，读档后由 `effect_start` 重新开始）；有效果时清屏用颜色 16 而不是 0；
  转场函数里清屏的颜色是 `0x10101010`，随机位置前多取一次随机数；`trans_in`/`trans_out` 各 21 种；存档带写入时间（`flags[106..112]`）；
  设置不读 .ini，每次从固定值开始；调色板混色有三个（`pal_mix_text`、`pal_mix`、`pal_mix_nopresent`）。
- 调色板是 32 色（《雫》是 16）：`AnimatePalette(…, 32, …)`。剧本文件名是 `%03d.SCN`。
- 带 `2` 的文件（`mem2.c`、`sound2.c` 等）来自 To Heart，用 `match3.h`；全部做完后再按原版的分文件方式合并、统一名字。
- 名字来自《雫》里位置对应的函数，有的并不贴切，全部做完后再统一改。`symbols/functions.csv` 里的名字要和源码一致。
- `g_window_w`、`g_window_h` 是 `volatile WORD`（`WndProc` 里有空循环等它们变化）。
- To Heart 的源码比《雫》更接近：`script_run`、`event_run`（事件脚本解释器，0x40D260）、`WinMain`、`WndProc`、`menu_run` 都是照它改的。
  文字是 To Heart 式的二进制指令（0xAF 结束、0xB0 换行、0xB9/0xBA 定位）。
- 没用到的局部变量也会改变寄存器分配：`msg_redraw`、`text_redraw` 要保留 To Heart 的整套声明，`effect_start` 要留一个没用的 `BYTE v;`。
- `switch` 的跳转表按源码里 case 块的先后编号。原表里指向 default 却单独占一个编号的项，是只给没用到的变量赋值的 case
  （`case X: i = 0; break;`）。
- 每个分支末尾都重复的「判断 + 跳到同一段」说明源码里每个分支各写了一遍同样的收尾（例：`effect_start` 的 `SHOW()`、`script_run` 结尾的等待）。
- 对参数取地址（`*(WORD *)&wParam`）会让它进不了寄存器；`WndProc` 里要写 `(WORD)wParam`。
- 连续给全局变量赋值时，16 位的存储和其他宽度的存储交替排列，两类各自保持源码次序（`state_reset`）。
- `hunt.py` 只在完全匹配时写 `-o`；没到 100% 时它在屏幕上给出最好的声明顺序和剩下的差别，照着改源码再继续。
  源码里可以写 `@{甲@|乙@}` 让它连写法一起试。
- **函数前的占位还有两个位置要试：`#include <windows.h>` 之前，以及它和 `match.h` 之间。** 前者改变 Windows 函数（`mciSendCommand` 等）的编号，
  后者改变 `g_hwnd` 这类写在 `match.h` 里的变量；编译器按编号决定循环外先读哪个、几个调用相加时先调哪个、`cmp` 的操作数次序，都以 32 为周期。
  `cd_wait_end`、`WndProc` 是这样对上的。三处占位个数之和（模 32）不变时，函数里局部变量的编号不变，可以只调前两处。
- 没用到的局部变量按**大小**起作用（编译器的临时变量按栈上位置分到 32 个桶，每 4 字节一格）：`cd_wait_end` 要 16 字节。
- 循环计数变量换一个会影响整个函数：`in_18` 的三个循环不是同一个变量。
- 不产生代码的语句（空的 `switch (0) { case 0: ; }`）会多占一个临时变量，`WndProc` 的 `WM_CREATE` 靠它对上。原版那里写的是什么不知道。
- **会被编译器整段删掉的代码也会改变结果。** `save_read` 在 `if (size == 4206)` 里面又判断一次 `size != 4206`，不留下任何指令，
  但编译器从此不再认为 `ok` 是 0，`i` 才有自己的寄存器、和 0 比较才用立即数。To Heart 的同一个函数里正是这一段（代替外层的判断），
  所以推测原作两段都有；段里写什么从 exe 看不出来，是照 To Heart 写的。
- `cd_play`：加 1 之后的轨号要另用一个变量（`from = track + 1`，To Heart 也是这样），写成 `track++` 对不上。
  它还要单独一个文件：和 `cd_open`、`cd_poll` 放在一起时开头一个 `cmp` 的操作数会对调。

## 从源码运行

`tools/port.py --lvnsx <目录>` 把 `lvnsx/match/*.c` 翻成能在 64 位机器上跑的 C（和 `SAORIN.EXE` 同一套办法），
编译时加 `-DLVNSX -DLVNSX_SRC`，用同一个 `port/`：

```
python3 tools/port.py --lvnsx build/genx          # 要 pycparser 和 gcc（当预处理器用）
gcc -DLVNSX -DLVNSX_SRC -O1 -w -fsigned-char -fwrapv -fno-strict-aliasing -Iport -Ibuild/genx $(sdl2-config --cflags) \
  port/*.c build/genx/*.c -o build/lvnsx-src $(sdl2-config --libs) -lm
```

- `tools/lvnsx_inc/` 代替 Windows 头文件：类型按 Visual C++ 4.1 的 32 位布局，常量的值，句柄都是数。
- `__asm` 块逐条翻成 C（`port.py` 的 `Asm2`），寄存器是局部变量，标志位每条指令都算。
- 存档用的 4 个钩子（`rc_hook`）由 `port.py` 的 `HOOKS` 插在同样的 4 个函数开头；`port/lvnsx_save.c` 按地址调用游戏函数，
  走 `calls.c` 的 `src_call`。`AROUND` 里的函数另外包一层，开始和结束时通知 `port/lvnsx_play.c`
  （自动阅读、快进、已读记录、直接打开回想都靠它；翻译版没有，所以那几样在翻译版里不起作用）。入口直接调 `WinMain`，不经过 C 运行库的启动代码。
- 对照办法：`lvnsx/tools/keys.py <目录>` 生成按键文件，`lvnsx/tools/compare.sh <翻译版> <源码版> <游戏目录> <输出目录> <结束毫秒> <按键文件>…`
  两边同时跑，用假时钟（`RC_VCLOCK`）逐幅比较画面、每秒的声音采样、曲目和效果音的起止、每段文字开始时的存档状态。
  15 分钟的游戏时间约跑 45 秒。
- 已比到，全部相同：
  - 每次选第一项 1→2→4、第二项 1→3→4，以及随机选择的路线（剧本只有 1–4 号有正文，都走到了）。
  - 随机输入：左右键乱点、方向键、确定、取消、右键菜单、移植菜单的开关（当时经原来的设置对话框，现在的设置页已不用它）、存档、读档。
  - 剧本里很少用到的函数直接调用（按键文件里的 `ms:c:地址:参数`）：21 种转场的进和出、半幅转场、颜色特效、摇晃、制作名单、
    `text_show`、`text_show_wave`、等曲终。
  - 用 gcov 统计，194 个函数跑到 184 个，代码行约八成。没跑到的 10 个：`effect_claw`、`effect_claw2`、`effect_blood`
    （要的 `CLAW*`、`BLDW*`、`KZ_VD18` 不在 `MAXXDATA.PAK` 里，原版走到这里也会报「ファイルが見つかりません」）、`cg_load`、
    `enum_find_instance`、`mem_free_all`、`sjis_strlen` 和三个空函数。
- 对照时发现并修掉的翻译问题（都在 `tools/port.py`，`match/` 没动）：`GetAsyncKeyState` 的返回值要按 16 位有符号数
  （源码取它的 `HIWORD`，否则键盘没反应）；`*p++ += k` 的地址被算了两次（存档时写坏内存）。
- 看着像差别、其实不是的：字库只有 2452 个字，剧本 1 的第 0 段里有 3595 号字，拿它测 `text_show` 会读到字库后面的内存，两边不同。
- 没比过的：Switch 上的编译和运行；声音没有人实际听过；两边共用 `port/`，所以这里比不出 `port/` 自己和原版的差别。
