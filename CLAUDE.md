# 接手说明

用中文和用户交流。目标、进度、命令见 `README.md`。

## 范围

- 只写程序代码。奖励图（`BONUSCG*`）和其他成人图：不查看、不解包、不导出。测试用标题、菜单、小游戏的普通画面。
- 不提交游戏文件。仓库是公开的：提交前确认没有游戏数据、编译器、本机路径和私人信息。

## 这个 exe 的特点

- Debug 版，没有优化：机器码和源码基本逐句对应，照着反汇编写就行，不用猜寄存器。
- **局部变量的名字会改变它在栈上的位置。** 指令全对、只有 `[ebp-xx]` 不同时，换变量名，不要改逻辑。已知可用的名字：
  MCI 参数用 `mci`，`OpenFile` 的句柄用 `file`。规律：名字分到 16 个桶，从 `ebp` 往下按桶排，同桶里后声明的在前；
  单字母的桶是字符码 `& 15`（`p a b c … n o`，然后 `q` 与 `a` 同桶）。数组和结构体也一样。
- **`a < b`、`a + b` 先读哪个变量，与源码写法无关，只看符号在编译器内存里的先后**，也就是声明顺序；每约 17 个符号绕回一次。
  指令全对、只有操作数对调时，用 `tools/order.py`，或在文件开头加几个 `extern int pad0;`。
- 合并文件、增删声明都会移动后面的符号。`match/` 里的 `extern int pad0, …;` 只是占位，用来把次序调回原版，移植时可删。
  占位放在**函数原型之前**和放在全局变量之前，效果不同，两处都要试。`tools/merge.py` 会自动试；它重写整个文件，
  函数之间的手写注释会丢。
- 形如 `g_card_pairs` / `g_card_pairs_cpu` 的相邻变量有时要写成两个变量，有时要写成数组 `[0]`、`[1]`，才对得上。
- `x -= y` 编成 `xor/sub/neg/sub`；无符号 `p + n / 2`（2 字节元素）编成 `and ~1` 后「两倍减自己」；
  复合赋值两边一个 `int` 一个 `unsigned` 时不会编成对内存的 `add`；`switch` 末尾总多一个 `jmp`；`(char)` 参数要有函数原型。
- 全局变量是**结构体的成员**时，`基址 + n / 2` 会先读基址，编成 `mov eax,[g] / and ecx,~1 / sub / lea`；单独的变量总是先算 `n / 2`。
  所以看到先读基址的，就把它和相邻的变量写成一个结构体（例：`g_ex`，`title_logo.c`）。
- `while (1) { …; i++; }` 和 `for (;;)` 编出来不同：`for` 会先跳过一次递增。
- `return` 总会生成一个 `jmp` 到函数结尾，即使它就是下一句。函数结尾没有这个跳转的，最后一句不是 `return`。
- 同一个源文件的函数首尾相接，文件之间才按 16 字节对齐并填 `CC`。所以能看出原来的分文件方式（游戏部分约 47 个文件，
  0x401DC0–0x42ACCF），`match/` 里尽量按它分。
- 增量链接：调用先经过 0x401000 起的跳转表，两个工具都已处理，看到的是真正的目标。
- C 运行库从约 0x42ACD0 开始，用 4.1 的 `LIBCD.LIB` 确认了 197 个（`symbols/crt.txt`）；同样的检查 4.0 和 4.2 都明显更少。

## 移植的结构

- `tools/port.py`：读 `match/`，局部变量按原来的栈位置放在客体内存里。`match/` 是唯一底本，改动要能通过 `match.py`；
  只属于移植的改动写在 `port.py`（`port_only`）或 `port/`。用到新的 Windows 函数时加进 `port/api.h` 和 `port/win32.c`。
- 游戏线程不是真线程：`GetMessage` 里直接运行它，它看时钟、看按键、睡眠时顺便派发窗口消息。
- `LVNSX.EXE`：Switch 版从 `lvnsx/match/` 的源码编（`tools/port.py --lvnsx`，编译时加 `-DLVNSX -DLVNSX_SRC`）；翻译版只留作对照
  （`make -f Makefile.switch PROGRAM=lvnsx LVNSX_FROM=exe`）。翻译版：`tools/lvnsx.sh` 把整个 exe 翻成 `lvnsx/exe.c`（已提交，不要手改）。`port/` 是两个程序共用的，差别都在 `#ifdef LVNSX`：
  画面 640x400（`SCR_H`）、只有一个线程、消息由程序自己取，所以 `GetTickCount` 里不派发消息。只有它用的接口在 `api.h` 末尾。
  番外編的设置页、按键页、存读档页和配置文件在 `port/lvnsx_menu.c`，自动阅读、快进、已读、跳过标志在 `port/lvnsx_play.c`
  （`tools/port.py` 的 `AROUND` 让它知道哪些函数正在运行）；さおりん的菜单仍在 `overlay.c`。菜单用字按 `KNJ_ALL.KNJ` 的编号写在 `lvnsx_menu.c`，加了新字要补编号，否则日志里报 `[menu] no character`。改了 `port/` 后两个程序都要编译、都要跑。
- 选择画面（`port/launcher.c`）在 `saorin-nx.nro` 里，两个程序没有合并：用 `envSetNextLoad` 互相启动，`--back` 是番外編的返回路径。
  所有正常结束的地方都要在释放画面和声音之后调用 `next_go()`；关窗口（`g_quit`）时不返回。
- LVNSX 的存档（`port/lvnsx_save.c`）：`tools/lvnsx.sh` 里的 `HOOKS` 让翻译器在 4 个函数开头插入 `rc_hook()`。存的是 `0x41a440` 那块状态
  （每段文字开头由 `0x40e7a0` 更新），读档在等按键（`0x404630`、`0x401db0`）或开始新游戏（`0x40b480`）时进行。它开头是《雫》的画面，但作品是「痕」番外編，别弄混。
- `MessageBoxA` 是真的对话框（`overlay.c` 的 `ov_ask`），等玩家选。正在显示一段文字时（`g_state == 11`）「終了」不询问、只结束这一段，原版如此。
- 打包网页：https://760194962.github.io/saorin-decomp/ （推送到 `main` 后由 Actions 部署），源码是 `web/index.html`，Actions 用 `tools/packer.py` 把两个 NRO 内嵌进去，两个都放在 `switch/saorin-nx/`。改了文件名、文件大小检查或按键后要同步改它。
- 屏幕是 256 色的：`g_idx` 存颜色号，换调色板时整屏重新上色，淡入淡出全靠它。
- 按键状态按「已取出的消息」算，不按实际时刻算，否则快速按放会漏键。
- 调试用的环境变量：`RC_MSGLOG=1`（番外編：每段文字开始时记下剧本位置和状态校验值，用来对照翻译版和源码版）、`RC_SHOTS=<目录>` 截图、`RC_SHOT_MS`、`RC_KEYS` 脚本按键（`ms:虚拟键` 直接给游戏；`ms:k:扫描码`、`ms:t:x:y` 是真按键和点击，会经过移植菜单和对话框；`ms:b:按钮:1或0` 是手柄按钮，100、101 是 ZL、ZR）、`RC_CTL=<文件>` 运行中追加按键（格式见
  `port/win32.c` 的 `script_keys`）、`RC_FAST=<倍速>`、`RC_POINTER=x,y`（不用摇杆，在该处画出摇杆指针）、`RC_FIXED_TIME`、`RC_TRACE=1`。
  逐帧比较两个版本用 `RC_VCLOCK=10`（假时钟，等消息和睡眠时才走，不真的等）、`RC_VEND`（结束毫秒）、`RC_VLOG=<文件>`（画面和声音的校验值），
  只属于番外編的 `RC_KEYS` 写法 `ms:c:地址:a:b`（调用游戏函数）、`ms:w:地址:值`（写一个字节）；右键点击是 `ms:r:x:y`。脚本见 `lvnsx/tools/compare.sh`。无窗口运行加 `SDL_VIDEODRIVER=dummy`。

## 建议顺序

1. 356 个函数已全部匹配，`tools/build.py` 用 `match/`、`link/` 链接出的整个 exe 也和原版相同；改动后两样都要保持
   （改了变量或表，`link/data.c` 要跟着改）。命名和分文件已完成（`match/` 49 个文件）。还可以做：给局部变量、参数和结构体起名（局部变量名会动栈位置，参数名不会）。
   改名只改 `symbols/names.txt` 再跑 `tools/rename.py`，不要手工替换。名字是推测的，发现不对就改；把握较小的是
   `race_run.c` 里马的各种状态和 `chip`、`map_draw_*` 这类贴图函数。文字里的 `{c17b16…k}` 是排版指令。
2. 移植（`port/`、`tools/port.py`）：等用户上真机的结果。`SAORIN.EXE` 没有测过奖励图，也没有从头打到通关；
   `LVNSX.EXE` 剧本自动跑到过制作名单，事件图（`V*.LFG`）没有看过。

3. `LVNSX.EXE` 的反编译（`lvnsx/match/`、`lvnsx/tools/`，做法见 `lvnsx/README.md`）：194 个函数已全部匹配，`lvnsx/tools/build.py` 链接出的整个 exe 也和原版相同；改动后两样都要保持。
   还可以做：整理命名；真机没问题后淘汰 `lvnsx/exe.c`。`tools/lvnsx.sh` 只重写 `lvnsx/exe.c`、`imports.h`、`program.h`。

每次提交前跑一次不带文件参数的 `match.py`，匹配数不能减少，并更新 README 的进度表。
