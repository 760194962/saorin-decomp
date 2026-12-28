extern int pad0;extern int pad1;extern int pad2;extern int pad3;extern int pad4;extern int pad5;extern int pad6;extern int pad7;extern int pad8;extern int pad9;

// SYMBOL 0x41797E sub_41797e
// SYMBOL 0x43D808 g_43d808
// SYMBOL 0x45ACAC g_45acac
// SYMBOL 0x45ACB0 g_45acb0

int sub_41797e();
extern int g_43d808[];
extern int g_45acac;
extern int g_45acb0;

// FUNCTION 0x419DF2
int sub_419df2(void)
{
    int p;
    int a;

    g_45acac = 0;
    p = (int)&g_45acb0;
    for (a = 0; a < 5; a++) {
        *(int *)p = 38;
        *(int *)(p + 4) = g_43d808[a];
        *(int *)(p + 8) = 6;
        *(int *)(p + 12) = a + 65;
        *(int *)(p + 16) = 0;
        *(int *)(p + 20) = 0;
        *(int *)(p + 24) = (unsigned)sub_41797e(2) % 400;
        *(int *)(p + 28) = (unsigned)sub_41797e(2) % 6 + 5;
        *(int *)(p + 32) = (unsigned)sub_41797e(2) % 100 + (unsigned)sub_41797e(2) % 50 + (unsigned)sub_41797e(2) % 30;
        *(int *)(p + 36) = (unsigned)sub_41797e(2) % 100 + (unsigned)sub_41797e(2) % 50 + (unsigned)sub_41797e(2) % 30;
        *(int *)(p + 40) = (unsigned)sub_41797e(2) % 5 + 1;
        *(int *)(p + 44) = (unsigned)sub_41797e(2) % 100 + 10;
        *(int *)(p + 52) = (unsigned)sub_41797e(2) % 70 + 10;
        if ((unsigned)*(int *)(p + 36) <= 50) {
            *(int *)(p + 36) = 0;
            *(int *)(p + 24) = 0;
        }
        if ((unsigned)*(int *)(p + 28) <= 6) {
            *(int *)(p + 52) += 20;
        }
        *(int *)(p + 48) = 0;
        *(int *)(p + 48) += *(int *)(p + 28) * 2;
        *(unsigned *)(p + 48) += (unsigned)*(int *)(p + 32) >> 2;
        p += 56;
    }
}
