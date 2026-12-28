#include <windows.h>

int file_save();
int key_down();
int mem_copy();
int screen_flip_rows();
int screen_show();
int str_printf();

extern int g_screen_w;
extern int g_screen_h;
extern char *g_screen;
extern int g_shot_no;
extern char g_pal_org[];
extern char g_pal_org_g[];
extern char g_pal_org_b[];

// FUNCTION 0x4274D0
int debug_peek(void)
{
    if (key_down(17)) {
        screen_flip_rows();
        screen_show();
        screen_flip_rows();
        Sleep(10);
        if (key_down(16)) {
            Sleep(90);
            if (key_down(18)) {
                Sleep(990);
            }
        }
    }
}

// FUNCTION 0x42753B
int debug_screenshot(void)
{
    int n;
    HGLOBAL mem;
    int j, i;
    BITMAPFILEHEADER bf;
    char *data;
    BITMAPINFOHEADER ih;
    char line[40], *quad, *p;

    if (!key_down(VK_SHIFT)) {
        return;
    }
    if (!g_screen) {
        return;
    }
    screen_flip_rows();
    n = 0 - g_screen_w & 3;
    ih.biSize = sizeof ih;
    ih.biWidth = g_screen_w;
    ih.biHeight = g_screen_h;
    ih.biPlanes = 1;
    ih.biBitCount = 8;
    ih.biCompression = 0;
    ih.biSizeImage = (g_screen_w + n) * g_screen_h;
    ih.biXPelsPerMeter = 0;
    ih.biYPelsPerMeter = 0;
    ih.biClrUsed = 0;
    ih.biClrImportant = 0;
    bf.bfType = 0x4d42;                     // "BM"
    bf.bfOffBits = sizeof bf + sizeof ih + 256 * 4;
    bf.bfSize = ih.biSizeImage + bf.bfOffBits;
    bf.bfReserved1 = 0;
    bf.bfReserved2 = 0;
    mem = GlobalAlloc(GMEM_MOVEABLE | GMEM_DDESHARE | GMEM_ZEROINIT, bf.bfSize);
    p = GlobalLock(mem);
    mem_copy(p, &bf, sizeof bf);
    p += sizeof bf;
    mem_copy(p, &ih, sizeof ih);
    p += sizeof ih;
    quad = p;
    quad += 4;
    for (i = 0; i < 255; i++) {
        quad[2] = g_pal_org[i * 4];
        quad[1] = g_pal_org_g[i * 4];
        quad[0] = g_pal_org_b[i * 4];
        quad += 4;
    }
    p = quad;
    data = g_screen + (g_screen_h - 1) * g_screen_w;
    for (i = 0; i < g_screen_h; i++) {
        for (j = 0; j < g_screen_w; j++) {
            *p = *data;
            data++;
            p++;
        }
        p += n;
        data -= g_screen_w * 2;
    }
    GlobalUnlock(mem);
    p = GlobalLock(mem);
    str_printf(line, "SMP_%03d.bmp", g_shot_no);
    file_save(line, p, bf.bfSize, 1);
    GlobalUnlock(mem);
    GlobalFree(mem);
    g_shot_no++;
    if (g_shot_no == 1000) {
        g_shot_no = 0;
    }
}

// FUNCTION 0x4277A9
int nop_4277a9(void)
{
}

// FUNCTION 0x4277B4
int nop_4277b4(void)
{
}
