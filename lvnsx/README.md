# LVNSX.EXE 的反编译（进行中）

`LVNSX.EXE`（「痕」－番外編－，95,744 字节，SHA-1 `3c6ab01c5aefe17adf9380997b0377617fc01791`，1996-10-28）的逐字节匹配反编译。
要用没打过 `_inmm.dll` 补丁的原版。移植目前仍用机器翻译的 `exe.c`，不用这里的源码。

| | |
|---|---|
| 编译器 | Visual C++ 4.1（链接器 3.10），选项 `/O2 /Gy`；运行库用 4.1 的 `LIBC.LIB` 确认了 39 个函数，从 `0x410C80` 开始 |
| 游戏代码 | `0x401000`–`0x410C80`，约 195 个函数（边界自动识别），64,640 字节 |
| 已匹配 | 75 个，9,343 字节 |
| 已搬来、还没对上 | 41 个（`match/` 里跑 `match.py` 显示 `diff` 的） |
| 还没开始 | 81 个，38,242 字节（`asm.py --todo`） |

引擎和《痕》本篇（`KIZUATO.EXE`，1996-07-18）最接近：按指令片段估计约 80% 的代码相同，和《雫》约 50%。
能借的源码来自 `lvns1-decomp`（《雫》）和 `lvns3-decomp`（To Heart），工具也是从 `lvns1-decomp` 拿来的。

```
pip install capstone pefile
python lvnsx/tools/match.py  --vc <MSVC410> --exe LVNSX.EXE                 # 全部重新编译并比较
python lvnsx/tools/match.py  --vc <MSVC410> --exe LVNSX.EXE -d 函数 lvnsx/match/x.c   # 看某个函数的差异
python lvnsx/tools/asm.py    --exe LVNSX.EXE --todo                        # 还没写的函数
python lvnsx/tools/asm.py    --exe LVNSX.EXE 40A340                        # 带名字的反汇编
python lvnsx/tools/vary.py   --vc <MSVC410> --exe LVNSX.EXE --ctx 40 lvnsx/match/x.c 函数   # 试不同个数的占位声明
python lvnsx/tools/symbols.py                                              # 把 // SYMBOL 行收进 symbols/*.csv
```

## 接着做要知道的

- 写法经验见 `lvns1-decomp` 的 `CLAUDE.md` 和 `lvns3-decomp/match/README.md`，大部分照样适用。
- 和 4.0 不同的一点：比较两个操作数时先读哪个，不看源码写法，看声明的先后（和 `SAORIN.EXE` 一样）。只差 `cmp a,b` / `cmp b,a` 时，
  调声明顺序或用 `hunt.py`，不要改逻辑。
- 从别的文件里拿掉前面的函数会改变后面函数的寄存器分配；`vary.py --ctx` 会在函数前补 `extern int ctx_…` 占位。
- 存档结构 `g_state` 在 `0x4193C0`，4206 字节（`match/state.h`），`0x41A440` 是同布局的副本。成员名沿用《雫》的，位置不同；
  `a56`、`cg_no`、`chr_count` 的位置是猜的。《雫》源码里独立声明的 `g_scn_no`、`g_chr_r` 之类要改成 `g_state` 的成员。
- 调色板是 32 色（《雫》是 16）：`AnimatePalette(…, 32, …)`。剧本文件名是 `%03d.SCN`。
- 带 `2` 的文件（`mem2.c`、`sound2.c` 等）来自 To Heart，用 `match3.h`；全部做完后再按原版的分文件方式合并、统一名字。
- 名字来自《雫》里位置对应的函数，有的并不贴切（例：`0x401710` 现在叫 `pal_mix_nopresent`，其实结尾会刷新画面）。
