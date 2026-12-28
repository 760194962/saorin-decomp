#include <windows.h>

// SYMBOL 0x406BD9 sub_406bd9
// SYMBOL 0x42821A sub_42821a
// SYMBOL 0x45ABA4 g_45aba4

int sub_406bd9();
int sub_42821a();
extern int g_45aba4;

// FUNCTION 0x427E98
int sub_427e98(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    int p;

    sub_406bd9(a6);
    while (1) {
        p = *(unsigned char *)a1;
        if (!p) {
            return;
        }
        if ((unsigned)p < 128 || ((unsigned)p >= 160 && (unsigned)p <= 223 || (unsigned)p >= 254)) {
            sub_42821a(p, a2, a3, g_45aba4, a4, a5, a7);
            a2 += g_45aba4;
            a1++;
        } else {
            p <<= 8;
            a1++;
            p |= *(unsigned char *)a1;
            sub_42821a(p, a2, a3, g_45aba4, a4, a5, a7);
            a2 += g_45aba4;
            a1++;
        }
    }
}
