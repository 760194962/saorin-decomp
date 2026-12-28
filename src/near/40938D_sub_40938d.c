
// SYMBOL 0x41342A sub_41342a
// SYMBOL 0x43D958 g_43d958
// SYMBOL 0x4563E0 g_4563e0
// SYMBOL 0x456418 g_456418
// SYMBOL 0x45641C g_45641c
// SYMBOL 0x45AB14 g_45ab14
// SYMBOL 0x45AB1C g_45ab1c

int sub_41342a();
extern int g_43d958;
extern int g_4563e0;
extern int g_456418;
extern int g_45641c;
extern int g_45ab14;
extern int g_45ab1c;

// FUNCTION 0x40938D
int sub_40938d(void)
{
    int p;
    int a;
    int b;
    int c;

    if (!g_45ab14 || !g_45ab1c) {
        return;
    }
    if (g_456418 >= 9) {
        g_456418 = 0;
    }
    b = g_456418 * 256 + (int)&g_43d958;
    p = g_45ab14;
    if ((unsigned)*(int *)p > 0) {
        a = *(int *)(p + 4);
        c = g_45ab14 + (unsigned)a / 2 * 2;
        sub_41342a(320, 110, c, 0, 0, g_45ab1c, 0, 0, 0, 0, 0, 0, 0, -1, 0, b);
    }
    if (g_45641c == 1 && (unsigned)*(int *)p > 23) {
        a = *(int *)(p + 96);
        c = g_45ab14 + (unsigned)a / 2 * 2;
        sub_41342a(430, 445, c, 0, 0, g_45ab1c, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
    if (g_4563e0 == 1 && (unsigned)*(int *)p > 24) {
        a = *(int *)(p + 100);
        c = g_45ab14 + (unsigned)a / 2 * 2;
        sub_41342a(320, 220, c, 0, 0, g_45ab1c, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
}
