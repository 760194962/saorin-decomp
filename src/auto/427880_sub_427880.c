#include <windows.h>

// SYMBOL 0x406BD9 sub_406bd9
// SYMBOL 0x428095 sub_428095
// SYMBOL 0x45ABA4 g_45aba4

int sub_406bd9();
int sub_428095();
extern int g_45aba4;

// FUNCTION 0x427880
int sub_427880(int a1, int a2, int a3, int a4, int a5, int a6)
{
    int p;

    sub_406bd9(a6);
    while (1) {
        p = *(unsigned char *)a1;
        if (!p) {
            return;
        }
        if ((unsigned)p < 128 || ((unsigned)p >= 160 && (unsigned)p <= 223 || (unsigned)p >= 254)) {
            sub_428095(p, a2, a3, g_45aba4, a4, a5);
            a2 += g_45aba4;
            a1++;
        } else {
            p <<= 8;
            a1++;
            p |= *(unsigned char *)a1;
            sub_428095(p, a2, a3, g_45aba4, a4, a5);
            a2 += g_45aba4;
            a1++;
        }
    }
}
