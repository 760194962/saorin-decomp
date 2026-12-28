#include <windows.h>

// SYMBOL 0x401FB4 sub_401fb4

int sub_401fb4();

// FUNCTION 0x4021A4
int sub_4021a4(int a1, int a2)
{
    int p;
    int a;
    int b[34];
    int c;
    int d;

    c = 0;
    a = 0;
    if (sub_401fb4(a1, 0, 0) == 1) {
        d = OpenFile(a1, (int)b, 0);
        if (d != -1) {
            a = _llseek(d, 0, 2);
            _llseek(d, 0, 0);
            c = GlobalAlloc(8258, a + 15);
            p = GlobalLock(c);
            _lread(d, p, a);
            _lclose(d);
            GlobalUnlock(c);
        }
    }
    *(int *)a2 = c;
    return a;
}
