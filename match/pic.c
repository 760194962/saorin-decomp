#include <windows.h>

int file_ask();
int file_load_ask();
int pak_load();
int pal_apply();
int pal_load();
int pal_load_file();
int path_set_ext();
int screen_put();
int str_copy();
int pic_free(int a1);

extern int g_pic_opaque[];
extern int g_pic_show[];
extern int g_pic_x[];
extern int g_pic_y[];
extern int g_pic_mem[];
extern int g_pic_data[];
extern int g_pic_color[];
extern int g_pic_mesh[];
extern int g_pic_mesh_color[];
extern int g_mesh;

// FUNCTION 0x406EC0
int pic_init(void)
{
    int p;

    for (p = 0; p < 30; p++) {
        g_pic_opaque[p * 9] = 0;
        g_pic_show[p * 9] = 0;
        g_pic_x[p * 9] = 0;
        g_pic_y[p * 9] = 0;
        g_pic_mem[p * 9] = 0;
        g_pic_data[p * 9] = 0;
        g_pic_color[p * 9] = -1;
        g_pic_mesh[p * 9] = -1;
        g_pic_mesh_color[p * 9] = -1;
    }
}

// FUNCTION 0x406F85
int pic_load_file(int a1, int a2)
{
    int p[13];

    if (a2 < 30 && file_ask(a1, 0, 0)) {
        pic_free(a2);
        file_load_ask(a1, a2 * 36 + (int)g_pic_opaque + 16);
        if (g_pic_mem[a2 * 9]) {
            g_pic_data[a2 * 9] = GlobalLock(g_pic_mem[a2 * 9]);
            str_copy((int)p, a1);
            path_set_ext((int)p, "c16");
            pal_load_file((int)p);
        }
    }
    pal_apply();
}

// FUNCTION 0x407046
int pic_load(int a1, int a2, int a3)
{
    int p[13];

    if (a3 < 30) {
        pic_free(a3);
        pak_load(a1, a2, 1, a3 * 36 + (int)g_pic_opaque + 16);
        if (g_pic_mem[a3 * 9]) {
            g_pic_data[a3 * 9] = GlobalLock(g_pic_mem[a3 * 9]);
            str_copy((int)p, a2);
            path_set_ext((int)p, "c16");
            pal_load(a1, (int)p);
        }
    }
    pal_apply();
}

// FUNCTION 0x4070F9
int pic_free(int a1)
{
    if (a1 < 30 && g_pic_mem[a1 * 9]) {
        GlobalUnlock(g_pic_mem[a1 * 9]);
        GlobalFree(g_pic_mem[a1 * 9]);
        g_pic_opaque[a1 * 9] = 0;
        g_pic_show[a1 * 9] = 0;
        g_pic_x[a1 * 9] = 0;
        g_pic_y[a1 * 9] = 0;
        g_pic_mem[a1 * 9] = 0;
        g_pic_data[a1 * 9] = 0;
        g_pic_color[a1 * 9] = -1;
        g_pic_mesh[a1 * 9] = -1;
        g_pic_mesh_color[a1 * 9] = -1;
    }
}

// FUNCTION 0x4071E3
int pic_free_all(void)
{
    int p;

    for (p = 0; p < 30; p++) {
        if (g_pic_mem[p * 9]) {
            GlobalUnlock(g_pic_mem[p * 9]);
            GlobalFree(g_pic_mem[p * 9]);
            g_pic_opaque[p * 9] = 0;
            g_pic_show[p * 9] = 0;
            g_pic_x[p * 9] = 0;
            g_pic_y[p * 9] = 0;
            g_pic_mem[p * 9] = 0;
            g_pic_data[p * 9] = 0;
            g_pic_color[p * 9] = -1;
            g_pic_mesh[p * 9] = -1;
            g_pic_mesh_color[p * 9] = -1;
        }
    }
}

// FUNCTION 0x4072E4
int pic_draw_all(void)
{
    int p;
    int a;
    int b;
    int c;
    int d;
    int e;

    for (c = 0; c < 30; c++) {
        if (g_pic_show[c * 9] == 1 && g_pic_data[c * 9]) {
            d = g_pic_mesh[c * 9];
            if (d == -1 || d >= 9) {
                e = 0;
            } else {
                e = d * 256 + (int)&g_mesh;
            }
            p = g_pic_data[c * 9];
            a = *(unsigned short *)p;
            p += 2;
            b = *(unsigned short *)p;
            p += 2;
            screen_put(p, a, b, 0, 0, g_pic_x[c * 9], g_pic_y[c * 9], g_pic_opaque[c * 9], e, g_pic_mesh_color[c * 9], g_pic_color[c * 9]);
        }
    }
}
