
// SYMBOL 0x41342A spr_draw
// SYMBOL 0x43D958 g_mesh
// SYMBOL 0x4563E0 g_title_menu_on
// SYMBOL 0x456418 g_title_mesh
// SYMBOL 0x45641C g_title_start_on
// SYMBOL 0x45AB14 g_ex_spr
// SYMBOL 0x45AB1C g_ex_cip

int spr_draw();
extern int g_mesh;
extern int g_title_menu_on;
extern int g_title_mesh;
extern int g_title_start_on;
extern int g_ex_spr;
extern int g_ex_cip;

// FUNCTION 0x40938D
int title_draw_logo(void)
{
    int p;
    int a;
    int b;
    int c;

    if (!g_ex_spr || !g_ex_cip) {
        return;
    }
    if (g_title_mesh >= 9) {
        g_title_mesh = 0;
    }
    b = g_title_mesh * 256 + (int)&g_mesh;
    p = g_ex_spr;
    if ((unsigned)*(int *)p > 0) {
        a = *(int *)(p + 4);
        c = g_ex_spr + (unsigned)a / 2 * 2;
        spr_draw(320, 110, c, 0, 0, g_ex_cip, 0, 0, 0, 0, 0, 0, 0, -1, 0, b);
    }
    if (g_title_start_on == 1 && (unsigned)*(int *)p > 23) {
        a = *(int *)(p + 96);
        c = g_ex_spr + (unsigned)a / 2 * 2;
        spr_draw(430, 445, c, 0, 0, g_ex_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
    if (g_title_menu_on == 1 && (unsigned)*(int *)p > 24) {
        a = *(int *)(p + 100);
        c = g_ex_spr + (unsigned)a / 2 * 2;
        spr_draw(320, 220, c, 0, 0, g_ex_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
    }
}
