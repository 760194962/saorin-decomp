#include <windows.h>

int clip_midpoint(int a1, int a2, int a3, int a4, int a5);

extern int g_screen_w;
extern int g_screen_h;

// FUNCTION 0x408230
int clip_line(int a1, int a2, int a3, int a4)
{
    int P;
    int p;
    int q;
    int a;
    int r;
    int s;
    int c;
    int t;
    int d;
    int u;
    int e;
    int v;
    int f;
    int w;
    int g;
    int b;
    int x;
    int h;
    int y;
    int i;
    int j[1];
    int k;
    int l;
    int m;
    int n;
    int o[1];

    a = 0;
    s = 0;
    p = g_screen_w - 1;
    c = g_screen_h - 1;
    u = a + 0x80000000;
    r = s + 0x80000000;
    g = p + 0x80000000;
    t = c + 0x80000000;
    for (f = 0; f < 4; f++) {
        j[f] = 0;
        o[f] = 0;
    }
    if (*(int *)a1 < a) {
        i = 1;
    } else if (*(int *)a1 > p) {
        x = 1;
    }
    if (*(int *)a2 < s) {
        j[0] = 1;
    } else if (*(int *)a2 > c) {
        y = 1;
    }
    if (*(int *)a3 < a) {
        m = 1;
    } else if (*(int *)a3 > p) {
        l = 1;
    }
    if (*(int *)a4 < s) {
        o[0] = 1;
    } else if (*(int *)a4 > c) {
        n = 1;
    }
    for (f = 0; f < 4; f++) {
        if (j[f] == 1 && o[f] == 1) {
            return 1;
        }
    }
    P = *(int *)a1 + 0x80000000;
    v = P;
    d = *(int *)a2 + 0x80000000;
    h = d;
    q = *(int *)a3 + 0x80000000;
    w = q;
    e = *(int *)a4 + 0x80000000;
    k = e;
    for (f = 0; f < 4; f++) {
        if (j[f] == 1) {
            if (i == 1) {
                b = clip_midpoint(v, h, w, k, u);
                if ((unsigned)b >= r && (unsigned)b <= t) {
                    P = u;
                    d = b;
                    break;
                }
            }
            if (x == 1) {
                b = clip_midpoint(w, k, v, h, g);
                if ((unsigned)b >= r && (unsigned)b <= t) {
                    P = g;
                    d = b;
                    break;
                }
            }
            if (j[0] == 1) {
                b = clip_midpoint(h, v, k, w, r);
                if ((unsigned)b >= u && (unsigned)b <= g) {
                    P = b;
                    d = r;
                    break;
                }
            }
            if (y == 1) {
                b = clip_midpoint(k, w, h, v, t);
                if ((unsigned)b >= u && (unsigned)b <= g) {
                    P = b;
                    d = t;
                    break;
                }
            }
            return 1;
        }
    }
    for (f = 0; f < 4; f++) {
        if (o[f] == 1) {
            if (m == 1) {
                b = clip_midpoint(w, k, v, h, u);
                if ((unsigned)b >= r && (unsigned)b <= t) {
                    q = u;
                    e = b;
                    break;
                }
            }
            if (l == 1) {
                b = clip_midpoint(v, h, w, k, g);
                if ((unsigned)b >= r && (unsigned)b <= t) {
                    q = g;
                    e = b;
                    break;
                }
            }
            if (o[0] == 1) {
                b = clip_midpoint(k, w, h, v, r);
                if ((unsigned)b >= u && (unsigned)b <= g) {
                    q = b;
                    e = r;
                    break;
                }
            }
            if (n == 1) {
                b = clip_midpoint(h, v, k, w, t);
                if ((unsigned)b >= u && (unsigned)b <= g) {
                    q = b;
                    e = t;
                    break;
                }
            }
            return 1;
        }
    }
    *(int *)a1 = P + 0x80000000;
    *(int *)a2 = d + 0x80000000;
    *(int *)a3 = q + 0x80000000;
    *(int *)a4 = e + 0x80000000;
    return 0;
}

// FUNCTION 0x408741
int clip_midpoint(int a1, int a2, int a3, int a4, int a5)
{
    __asm {
            push esi
            push edi
            mov eax, dword ptr a1
            mov ebx, dword ptr a3
            mov ecx, dword ptr a2
            mov edx, dword ptr a4
            mov esi, eax
            add esi, ebx
            rcr esi, 1
            mov edi, ecx
            add edi, edx
            rcr edi, 1
        A_408763:
            cmp esi, dword ptr a5
            je A_4087a2
            ja A_40878a
            mov eax, esi
            add esi, ebx
            rcr esi, 1
            cmp esi, eax
            je A_4087a2
            mov ecx, edi
            add edi, edx
            rcr edi, 1
            jmp short A_408763
        A_40878a:
            mov ebx, esi
            add esi, eax
            rcr esi, 1
            cmp esi, ebx
            je A_4087a2
            mov edx, edi
            add edi, ecx
            rcr edi, 1
            jmp short A_408763
        A_4087a2:
            mov dword ptr a1, edi
            pop edi
            pop esi
    }
    return a1;
}
