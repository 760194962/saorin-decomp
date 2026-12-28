
// SYMBOL 0x41342A spr_draw
// SYMBOL 0x4174C0 draw_line
// SYMBOL 0x43CFE0 g_vote_x
// SYMBOL 0x43CFF0 g_vote_y
// SYMBOL 0x45A230 g_vote_now
// SYMBOL 0x45A700 g_vote_done
// SYMBOL 0x45A724 g_vote_page
// SYMBOL 0x45AB00 g_vote_rank
// SYMBOL 0x45AB14 g_ex_spr
// SYMBOL 0x45AB1C g_ex_cip

int spr_draw();
int draw_line();
extern int pad0;     // moves the symbols that follow in the compiler's memory
extern int g_vote_x[];
extern int g_vote_y[];
extern int g_vote_now[];
extern int g_vote_done[];
extern int g_vote_page;
extern int g_vote_rank[];
extern int g_ex_spr;
extern int g_ex_cip;

// FUNCTION 0x4115BF
int vote_draw(void)
{
    int a;
    int b;
    int c;
    int p;
    int d;
    int e;
    int f;

    if (!g_vote_page) {
        return;
    }
    if (g_vote_page == 1) {
        e = 0;
        p = 3;
    } else {
        e = 3;
        p = 4;
    }
    a = g_ex_spr;
    for (c = 0; p > c; c++) {
        if (g_vote_now[c]) {
            for (d = 0; g_vote_now[c] > d; d++) {
                draw_line(g_vote_x[c] + 32, g_vote_y[c] + 80 - d, g_vote_x[c] + 64, g_vote_y[c] + 80 - d, 19);
            }
        }
        if ((unsigned)(e + c) < *(int *)a) {
            b = *(int *)(a + (e + c) * 4 + 4);
            f = g_ex_spr + (unsigned)b / 2 * 2;
            spr_draw(g_vote_x[c], g_vote_y[c], f, 0, 0, g_ex_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
        }
        if (g_vote_done[c] == 1 && (unsigned)(g_vote_done[c] + 7) < *(int *)a) {
            b = *(int *)(a + g_vote_rank[c] * 4 + 32);
            f = g_ex_spr + (unsigned)b / 2 * 2;
            spr_draw(g_vote_x[c], g_vote_y[c] - 10, f, 0, 0, g_ex_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
        }
    }
}
