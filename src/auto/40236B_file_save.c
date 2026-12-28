#include <windows.h>

// SYMBOL 0x401FB4 sub_401fb4

int sub_401fb4();

// FUNCTION 0x40236B
int file_save(int a1, int a2, int a3, int a4)
{
    int p[34];
    int a;

    if (sub_401fb4(a1, 1, a4) == 1) {
        a = OpenFile(a1, (int)p, 4097);
        if (a != -1) {
            _lwrite(a, a2, a3);
            _lclose(a);
            return 1;
        }
    }
    return 0;
}
