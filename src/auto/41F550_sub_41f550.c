#include <windows.h>

// SYMBOL 0x405460 sub_405460
// SYMBOL 0x406EC0 sub_406ec0
// SYMBOL 0x40EDB0 sub_40edb0
// SYMBOL 0x40F570 sub_40f570
// SYMBOL 0x41ADEC sub_41adec
// SYMBOL 0x41F71A sub_41f71a
// SYMBOL 0x41F725 sub_41f725
// SYMBOL 0x41F730 sub_41f730
// SYMBOL 0x424A26 sub_424a26
// SYMBOL 0x427F7C sub_427f7c
// SYMBOL 0x4285D2 sub_4285d2
// SYMBOL 0x459EBC g_459ebc
// SYMBOL 0x45A208 g_45a208
// SYMBOL 0x45A224 g_45a224
// SYMBOL 0x45A2BC g_45a2bc
// SYMBOL 0x45A710 g_text_dc
// SYMBOL 0x45A714 g_45a714
// SYMBOL 0x45A89C g_45a89c
// SYMBOL 0x45AA84 g_45aa84
// SYMBOL 0x45AB64 g_45ab64
// SYMBOL 0x45ABA0 g_45aba0
// SYMBOL 0x45ABA8 g_45aba8
// SYMBOL 0x45ABC4 g_45abc4
// SYMBOL 0x45AC7C g_45ac7c
// SYMBOL 0x45AC90 g_45ac90
// SYMBOL 0x45ACA0 g_45aca0

int sub_405460();
int sub_406ec0();
int sub_40edb0();
int sub_40f570();
int sub_41adec();
int sub_41f71a();
int sub_41f725();
int sub_41f730();
int sub_424a26();
int sub_427f7c();
int sub_4285d2();
extern int g_459ebc;
extern char g_45a208;
extern int g_45a224;
extern int g_45a2bc;
extern int g_text_dc;
extern int g_45a714;
extern int g_45a89c;
extern int g_45aa84;
extern int g_45ab64;
extern int g_45aba0;
extern int g_45aba8;
extern int g_45abc4;
extern int g_45ac7c;
extern int g_45ac90;
extern int g_45aca0;

// FUNCTION 0x41F550
int sub_41f550(int a1)
{
    int p;

    g_459ebc = a1;
    g_45aba8 = 640;
    g_45abc4 = 480;
    g_45a2bc = CreateSemaphoreA(0, 1, 1, "key_semaho");
    g_45a224 = CreateSemaphoreA(0, 1, 1, "palette_semaho");
    g_45ac7c = CreateSemaphoreA(0, 1, 1, "pcm_semaho");
    g_45ac90 = 0;
    g_45ab64 = 0;
    g_text_dc = GetDC(g_459ebc);
    sub_405460(g_459ebc);
    g_45a714 = GlobalAlloc(8258, g_45abc4 * g_45aba8);
    g_45aa84 = GlobalLock(g_45a714);
    g_45a208 = 0;
    g_45aca0 = 0;
    g_45aba0 = 0;
    sub_424a26();
    sub_40f570(g_text_dc);
    sub_427f7c();
    sub_4285d2();
    sub_406ec0();
    sub_41adec();
    sub_41f71a();
    sub_41f725();
    sub_41f730();
    SetTimer(g_459ebc, 1, 1000, 0);
    g_45a89c = CreateThread(0, 0, (int)sub_40edb0, 0, 0, (int)&p);
}
