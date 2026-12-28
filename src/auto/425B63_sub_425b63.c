#include <windows.h>

// SYMBOL 0x451238 g_451238
// SYMBOL 0x45123C g_45123c
// SYMBOL 0x451240 g_451240
// SYMBOL 0x451268 g_451268
// SYMBOL 0x45126C g_45126c
// SYMBOL 0x451270 g_451270
// SYMBOL 0x451274 g_451274
// SYMBOL 0x451278 g_451278
// SYMBOL 0x45127C g_45127c
// SYMBOL 0x451288 g_451288
// SYMBOL 0x45128C g_45128c
// SYMBOL 0x451290 g_451290
// SYMBOL 0x451294 g_451294
// SYMBOL 0x451298 g_451298
// SYMBOL 0x45129C g_45129c
// SYMBOL 0x456560 g_456560
// SYMBOL 0x456561 g_456561
// SYMBOL 0x456562 g_456562
// SYMBOL 0x456568 g_456568
// SYMBOL 0x45656D g_45656d
// SYMBOL 0x456580 g_456580
// SYMBOL 0x456585 g_456585
// SYMBOL 0x456586 g_456586
// SYMBOL 0x456587 g_456587
// SYMBOL 0x456588 g_456588
// SYMBOL 0x4565B8 g_4565b8
// SYMBOL 0x4565BA g_4565ba
// SYMBOL 0x4565C2 g_4565c2
// SYMBOL 0x4565C4 g_4565c4
// SYMBOL 0x4565C6 g_4565c6
// SYMBOL 0x4565C8 g_4565c8
// SYMBOL 0x45A244 g_45a244
// SYMBOL 0x45A2BC g_45a2bc
// SYMBOL 0x45A88C g_45a88c
// SYMBOL 0x45A890 g_45a890
// SYMBOL 0x45ABD0 g_45abd0
// SYMBOL 0x45ABD4 g_45abd4
// SYMBOL 0x45ABD8 g_45abd8
// SYMBOL 0x45ABDC g_45abdc
// SYMBOL 0x45ABE0 g_45abe0
// SYMBOL 0x45ABE4 g_45abe4
// SYMBOL 0x45ABE8 g_45abe8
// SYMBOL 0x45ABEC g_45abec
// SYMBOL 0x45ABF0 g_45abf0
// SYMBOL 0x45ABF4 g_45abf4
// SYMBOL 0x45ABF8 g_45abf8
// SYMBOL 0x45ABFC g_45abfc
// SYMBOL 0x45AC00 g_45ac00
// SYMBOL 0x45AC04 g_45ac04
// SYMBOL 0x45AC08 g_45ac08
// SYMBOL 0x45AC0C g_45ac0c
// SYMBOL 0x45AC10 g_45ac10
// SYMBOL 0x45AC14 g_45ac14
// SYMBOL 0x45AC18 g_45ac18
// SYMBOL 0x45AC1C g_45ac1c
// SYMBOL 0x45AC20 g_45ac20
// SYMBOL 0x45AC24 g_45ac24
// SYMBOL 0x45AC28 g_45ac28
// SYMBOL 0x45AC2C g_45ac2c
// SYMBOL 0x45AC30 g_45ac30
// SYMBOL 0x45AC34 g_45ac34
// SYMBOL 0x45AC38 g_45ac38
// SYMBOL 0x45AC3C g_45ac3c
// SYMBOL 0x45AC40 g_45ac40
// SYMBOL 0x45AC44 g_45ac44
// SYMBOL 0x45AC48 g_45ac48
// SYMBOL 0x45AC4C g_45ac4c
extern unsigned char g_451238;
extern unsigned char g_45123c;
extern unsigned char g_451240;
extern int g_45abf4;
extern int g_45ac24;
extern int g_45abd0;
extern int g_45ac28;
extern int g_45a2bc;
extern int g_45129c;
extern int g_451288;
extern int g_45ac20;
extern int g_45ac38;
extern int g_45ac18;
extern int g_45abe8;
extern int g_45abdc;
extern int g_45126c;
extern char g_456561;
extern char g_456562;
extern char g_456568;
extern char g_45656d;
extern char g_456580;
extern char g_456585;
extern char g_456586;
extern char g_456587;
extern char g_456588;
extern char g_4565b8;
extern char g_4565ba;
extern char g_4565c2;
extern char g_4565c4;
extern char g_4565c6;
extern char g_4565c8;
extern int g_45abfc;
extern int g_45128c;
extern int g_45a88c;
extern int g_45abd8;
extern int g_45ac10;
extern int g_456560;
extern int g_45abf8;
extern int g_45abe0;
extern int g_45ac4c;
extern int g_45abd4;
extern int g_451298;
extern int g_45ac3c;
extern int g_45abec;
extern int g_45abf0;
extern int g_45ac08;
extern int g_45ac04;
extern int g_45ac0c;
extern int g_451294;
extern int g_451270;
extern int g_45abe4;
extern int g_45ac40;
extern int g_451290;
extern int g_451274;
extern int g_45127c;
extern int g_45ac30;
extern int g_45a244;
extern int g_45ac44;
extern int g_451268;
extern int g_45ac34;
extern int g_45ac14;
extern int g_45ac00;
extern int g_45ac1c;
extern int g_451278;
extern int g_45ac2c;
extern int g_45ac48;
extern int g_45a890;

// FUNCTION 0x425B63
int sub_425b63(void)
{
    WaitForSingleObject(g_45a2bc, -1);
    GetKeyboardState((int)&g_456560);
    if (g_456561 & 128) {
        if (g_45a244 == 1) {
            if (g_45abd0 <= g_45a890 && (g_45abd8 >= g_45a890 && (g_45abd4 <= g_45a88c && g_45abdc >= g_45a88c))) {
                g_456586 = g_456586 | -128;
            } else if (g_45abe0 <= g_45a890 && (g_45abe8 >= g_45a890 && (g_45abe4 <= g_45a88c && g_45abec >= g_45a88c))) {
                g_456588 = g_456588 | -128;
            } else if (g_45abf0 <= g_45a890 && (g_45abf8 >= g_45a890 && (g_45abf4 <= g_45a88c && g_45abfc >= g_45a88c))) {
                g_456585 = g_456585 | -128;
            } else if (g_45ac00 <= g_45a890 && (g_45ac08 >= g_45a890 && (g_45ac04 <= g_45a88c && g_45ac0c >= g_45a88c))) {
                g_456587 = g_456587 | -128;
            } else if (g_45ac10 <= g_45a890 && (g_45ac18 >= g_45a890 && (g_45ac14 <= g_45a88c && g_45ac1c >= g_45a88c))) {
                g_456586 = g_456586 | -128;
                g_456585 = g_456585 | -128;
            } else if (g_45ac20 <= g_45a890 && (g_45ac28 >= g_45a890 && (g_45ac24 <= g_45a88c && g_45ac2c >= g_45a88c))) {
                g_456586 = g_456586 | -128;
                g_456587 = g_456587 | -128;
            } else if (g_45ac30 <= g_45a890 && (g_45ac38 >= g_45a890 && (g_45ac34 <= g_45a88c && g_45ac3c >= g_45a88c))) {
                g_456588 = g_456588 | -128;
                g_456585 = g_456585 | -128;
            } else if (g_45ac40 <= g_45a890 && (g_45ac48 >= g_45a890 && (g_45ac44 <= g_45a88c && g_45ac4c >= g_45a88c))) {
                g_456588 = g_456588 | -128;
                g_456587 = g_456587 | -128;
            }
        }
        g_45656d = g_45656d | -128;
    }
    if (g_456562 & 128) {
        g_456568 = g_456568 | -128;
    }
    if (g_456586 & 128 || g_4565c8 & 128) {
        g_451238 = g_451238 | 1;
    } else {
        g_451238 = g_451238 & ~1;
    }
    if (g_456588 & 128 || g_4565c2 & 128) {
        g_451238 = g_451238 | 4;
    } else {
        g_451238 = g_451238 & -5;
    }
    if (g_456585 & 128 || g_4565c4 & 128) {
        g_451238 = g_451238 | 8;
    } else {
        g_451238 = g_451238 & -9;
    }
    if (g_456587 & 128 || g_4565c6 & 128) {
        g_451238 = g_451238 | 2;
    } else {
        g_451238 = g_451238 & -3;
    }
    if (g_456568 & 128 || g_4565ba & 128) {
        g_451238 = g_451238 | 16;
    } else {
        g_451238 = g_451238 & -17;
    }
    if (g_45656d & 128 || (g_456580 & 128 || g_4565b8 & 128)) {
        g_451238 = g_451238 | 32;
    } else {
        g_451238 = g_451238 & -33;
    }
    if (g_456586 & 128 || g_4565c8 & 128) {
        g_45123c = g_45123c | 1;
        g_451268 = 0;
    } else {
        g_451268 = 1;
    }
    if (g_456588 & 128 || g_4565c2 & 128) {
        g_45123c = g_45123c | 4;
        g_45126c = 0;
    } else {
        g_45126c = 1;
    }
    if (g_456585 & 128 || g_4565c4 & 128) {
        g_45123c = g_45123c | 8;
        g_451270 = 0;
    } else {
        g_451270 = 1;
    }
    if (g_456587 & 128 || g_4565c6 & 128) {
        g_45123c = g_45123c | 2;
        g_451274 = 0;
    } else {
        g_451274 = 1;
    }
    if (g_456568 & 128 || g_4565ba & 128) {
        g_45123c = g_45123c | 16;
        g_451278 = 0;
    } else {
        g_451278 = 1;
    }
    if (g_45656d & 128 || (g_456580 & 128 || g_4565b8 & 128)) {
        g_45123c = g_45123c | 32;
        g_45127c = 0;
    } else {
        g_45127c = 1;
    }
    if (g_456586 & 128 || g_4565c8 & 128) {
        if (!g_451288) {
            g_451240 = g_451240 | 1;
            g_451288 = 1;
        }
    } else if (g_451288 == 2) {
        g_451288 = 0;
    }
    if (g_456588 & 128 || g_4565c2 & 128) {
        if (!g_45128c) {
            g_451240 = g_451240 | 4;
            g_45128c = 1;
        }
    } else if (g_45128c == 2) {
        g_45128c = 0;
    }
    if (g_456585 & 128 || g_4565c4 & 128) {
        if (!g_451290) {
            g_451240 = g_451240 | 8;
            g_451290 = 1;
        }
    } else if (g_451290 == 2) {
        g_451290 = 0;
    }
    if (g_456587 & 128 || g_4565c6 & 128) {
        if (!g_451294) {
            g_451240 = g_451240 | 2;
            g_451294 = 1;
        }
    } else if (g_451294 == 2) {
        g_451294 = 0;
    }
    if (g_456568 & 128 || g_4565ba & 128) {
        if (!g_451298) {
            g_451240 = g_451240 | 16;
            g_451298 = 1;
        }
    } else if (g_451298 == 2) {
        g_451298 = 0;
    }
    if (g_45656d & 128 || (g_456580 & 128 || g_4565b8 & 128)) {
        if (!g_45129c) {
            g_451240 = g_451240 | 32;
            g_45129c = 1;
        }
    } else if (g_45129c == 2) {
        g_45129c = 0;
    }
    ReleaseSemaphore(g_45a2bc, 1, 0);
}
