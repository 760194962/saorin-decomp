# saorin-nx

《さおりんといっしょ!!》（Leaf，1996 Fan Disc）的还原与 Nintendo Switch 移植。先逐字节匹配反编译 `SAORIN.EXE`
（主程序和小游戏），再移植；`LVNSX.EXE`（附赠剧本）走静态翻译。仓库里没有游戏文件和编译器。

`SAORIN.EXE`：363,008 字节，SHA-1 `67ffe3db5bfa5a286c53f17fe598e191ca28e473`，1996-11-05，Visual C++ 4.1 的 **Debug 版**（`/Od`，增量链接）。

| | 函数 | 字节 |
|---|---|---|
| 已匹配 | 17 | 1,039 |
| 还没写 | 339 | 133,337 |

没写的合计按函数开头识别，个别开头不同的函数会漏掉或并入前一个。

```
pip install capstone pefile
python tools/match.py --vc <MSVC410> --exe SAORIN.EXE            # 编译并比较；-d <函数|all> 看差异
python tools/asm.py   --exe SAORIN.EXE --todo                    # 没写的函数
python tools/asm.py   --exe SAORIN.EXE 40A7F9                    # 带名字的反汇编
```
Linux 还需要 `objdump` 和 [wibo](https://github.com/decompals/wibo)（编译时加 `-DWIBO_ENABLE_LTO=OFF`），并设 `WIBO=<路径>`。
编译器：`git clone https://github.com/archaic-msvc/msvc410`。
