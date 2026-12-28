#include <windows.h>

// SYMBOL 0x40236B file_save
// SYMBOL 0x417DDF sub_417ddf
// SYMBOL 0x41F7D0 str_printf
// SYMBOL 0x423C3E sub_423c3e
// SYMBOL 0x425B30 sub_425b30

int file_save();
int sub_417ddf();
int str_printf();
int sub_423c3e();
int sub_425b30();
extern int pad0;     // moves the symbols that follow in the compiler's memory
extern int g_45aba8;
extern int g_45abc4;
extern char *g_45aa84;
extern int g_4538e4;
extern char g_45ae70[];
extern char g_45ae71[];
extern char g_45ae72[];

// FUNCTION 0x42753B
int sub_42753b(void)
{
    int n;
    HGLOBAL mem;
    int j, i;
    BITMAPFILEHEADER bf;
    char *data;
    BITMAPINFOHEADER ih;
    char line[40], *quad, *p;

    if (!sub_425b30(VK_SHIFT)) {
        return;
    }
    if (!g_45aa84) {
        return;
    }
    sub_423c3e();
    n = 0 - g_45aba8 & 3;
    ih.biSize = sizeof ih;
    ih.biWidth = g_45aba8;
    ih.biHeight = g_45abc4;
    ih.biPlanes = 1;
    ih.biBitCount = 8;
    ih.biCompression = 0;
    ih.biSizeImage = (g_45aba8 + n) * g_45abc4;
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
    sub_417ddf(p, &bf, sizeof bf);
    p += sizeof bf;
    sub_417ddf(p, &ih, sizeof ih);
    p += sizeof ih;
    quad = p;
    quad += 4;
    for (i = 0; i < 255; i++) {
        quad[2] = g_45ae70[i * 4];
        quad[1] = g_45ae71[i * 4];
        quad[0] = g_45ae72[i * 4];
        quad += 4;
    }
    p = quad;
    data = g_45aa84 + (g_45abc4 - 1) * g_45aba8;
    for (i = 0; i < g_45abc4; i++) {
        for (j = 0; j < g_45aba8; j++) {
            *p = *data;
            data++;
            p++;
        }
        p += n;
        data -= g_45aba8 * 2;
    }
    GlobalUnlock(mem);
    p = GlobalLock(mem);
    str_printf(line, "SMP_%03d.bmp", g_4538e4);
    file_save(line, p, bf.bfSize, 1);
    GlobalUnlock(mem);
    GlobalFree(mem);
    g_4538e4++;
    if (g_4538e4 == 1000) {
        g_4538e4 = 0;
    }
}
