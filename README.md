# saorin-nx

《さおりんといっしょ!!》（Leaf，1996 Fan Disc）的还原与 Nintendo Switch 移植。先逐字节匹配反编译 `SAORIN.EXE`
（主程序和小游戏），再移植；`LVNSX.EXE`（附赠剧本）走静态翻译。仓库里没有游戏文件和编译器。

`SAORIN.EXE`：363,008 字节，SHA-1 `67ffe3db5bfa5a286c53f17fe598e191ca28e473`，1996-11-05，Visual C++ 4.1 的 **Debug 版**（`/Od`，增量链接）。

| | 函数 | 字节 |
|---|---|---|
| 已匹配 | 353 | 130,575 |
| 差一处写法（`src/near/`） | 3 | 2,364 |

游戏自己的代码（0x401DC0–0x42ACCF）就是这 356 个函数，中间没有空隙。`match/` 按原来的分文件方式放成
49 个源文件（`sound.c`、`race_run.c`、`card_draw.c` ……），函数和全局变量都有名字，总表是 `symbols/names.txt`。
原程序里没有名字，都是我们按代码的作用起的。局部变量和参数还是 `a1`、`p` 这样的字母，结构体写成「数组加间隔」
（如 `g_pic_x[p * 9]`），原来就是内联汇编的部分写成 `__asm`。

```
pip install capstone pefile
python tools/match.py --vc <MSVC410> --exe SAORIN.EXE            # 编译 match/ 并比较（约半分钟）；-d <函数|all> 看差异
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
