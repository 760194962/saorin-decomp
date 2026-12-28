#include <windows.h>



// FUNCTION 0x402294
int file_load(int a1, int a2)
{
    int p;
    int a;
    int b[34];
    int c;
    int d;

    c = 0;
    a = 0;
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
    *(int *)a2 = c;
    return a;
}
