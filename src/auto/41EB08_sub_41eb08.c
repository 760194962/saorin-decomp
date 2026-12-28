extern int pad0;extern int pad1;extern int pad2;extern int pad3;extern int pad4;extern int pad5;extern int pad6;extern int pad7;extern int pad8;

// SYMBOL 0x41797E sub_41797e
// SYMBOL 0x43EEC8 g_43eec8
// SYMBOL 0x45ACB0 g_45acb0

int sub_41797e();
extern int g_43eec8[];
extern int g_45acb0[];

// FUNCTION 0x41EB08
int sub_41eb08(int a1)
{
    int p;

    p = (int)g_45acb0 + a1 * 56;
    *(int *)(p + 8) = g_43eec8[*(int *)(p + 16)];
    (*(int *)(p + 16))++;
    if ((unsigned)*(int *)(p + 16) >= 20) {
        *(int *)(p + 16) = 0;
        if ((unsigned)((unsigned)sub_41797e(2) % 100) < *(int *)(p + 52)) {
            *(int *)(p + 36) = (unsigned)sub_41797e(2) % 100 + (unsigned)sub_41797e(2) % 80;
            *(int *)(p + 20) = 0;
            return;
        }
        if ((unsigned)((unsigned)sub_41797e(2) % 100) < 5) {
            *(int *)(p + 20) = 7;
            return;
        }
        *(int *)(p + 20) = 2;
    }
}
