
// SYMBOL 0x41342A spr_draw
// SYMBOL 0x41797E rnd
// SYMBOL 0x43C890 g_walk0_right
// SYMBOL 0x43C8A8 g_walk0_left
// SYMBOL 0x43C8C0 g_walk1_right
// SYMBOL 0x43C8E8 g_walk1_left
// SYMBOL 0x43C910 g_walk2_right
// SYMBOL 0x43C940 g_walk2_left
// SYMBOL 0x43C970 g_walk3_right
// SYMBOL 0x43C998 g_walk3_left
// SYMBOL 0x43C9C0 g_walk_dir
// SYMBOL 0x43C9CC g_walk3_dir
// SYMBOL 0x4563C0 g_walk_cel
// SYMBOL 0x4563CC g_walk3_cel
// SYMBOL 0x4563D0 g_walk_wait
// SYMBOL 0x4563DC g_walk3_wait
// SYMBOL 0x4563E8 g_walk_step
// SYMBOL 0x4563F4 g_walk3_step
// SYMBOL 0x4563F8 g_walk_x
// SYMBOL 0x456404 g_walk3_x
// SYMBOL 0x456408 g_walk_y
// SYMBOL 0x456414 g_walk3_y
// SYMBOL 0x45AB14 g_ex_spr
// SYMBOL 0x45AB1C g_ex_cip

int spr_draw();
int rnd();
extern int g_walk0_right[];
extern int g_walk0_left[];
extern int g_walk1_right[];
extern int g_walk1_left[];
extern int g_walk2_right[];
extern int g_walk2_left[];
extern int g_walk3_right[];
extern int g_walk3_left[];
extern int g_walk_dir[];
extern int g_walk3_dir;
extern int g_walk_cel[];
extern int g_walk3_cel;
extern int g_walk_wait[];
extern int g_walk3_wait;
extern int g_walk_step[];
extern int g_walk3_step;
extern int g_walk_x[];
extern int g_walk3_x;
extern int g_walk_y[];
extern int g_walk3_y;
extern int g_ex_spr;
extern int g_ex_cip;

// FUNCTION 0x408DD7
int title_draw_walkers(void)
{
    int p;
    int a;
    int b;
    int c;

    for (b = 0; b < 4; b++) {
        if (!g_walk_dir[b] && (b != 3 && (b != 2 || !g_walk3_dir))) {
            g_walk_y[b] = 350;
            g_walk_wait[b] = (unsigned)rnd(2) % 200 + 30;
            g_walk_step[b] = 0;
            g_walk_cel[b] = 10000;
            if ((unsigned)((unsigned)rnd(2) % 100) < 50) {
                g_walk_x[b] = -60;
                g_walk_dir[b] = 1;
            } else {
                g_walk_x[b] = 700;
                g_walk_dir[b] = 2;
            }
            if (b == 2) {
                g_walk3_dir = g_walk_dir[b];
                g_walk3_wait = g_walk_wait[b] + 80;
                g_walk3_step = g_walk_step[b];
                g_walk3_cel = g_walk_cel[b];
                g_walk3_x = g_walk_x[b];
                g_walk3_y = g_walk_y[b];
            }
        }
        g_walk_wait[b]--;
        if (g_walk_wait[b] <= 0 && g_walk_dir[b]) {
            if (g_walk_dir[b] == 1) {
                switch (b) {
                case 0:
                    g_walk_x[b] += 8;
                    g_walk_cel[b] = g_walk0_right[g_walk_step[b]];
                    g_walk_step[b]++;
                    if (g_walk_step[b] == 6) {
                        g_walk_step[b] = 0;
                    }
                    break;
                case 1:
                    g_walk_x[b] += 2;
                    g_walk_cel[b] = g_walk1_right[g_walk_step[b]];
                    g_walk_step[b]++;
                    if (g_walk_step[b] == 10) {
                        g_walk_step[b] = 0;
                    }
                    break;
                case 2:
                    g_walk_x[b] += 3;
                    g_walk_cel[b] = g_walk2_right[g_walk_step[b]];
                    g_walk_step[b]++;
                    if (g_walk_step[b] == 12) {
                        g_walk_step[b] = 0;
                    }
                    break;
                case 3:
                    g_walk_x[b] += 4;
                    g_walk_cel[b] = g_walk3_right[g_walk_step[b]];
                    g_walk_step[b]++;
                    if (g_walk_step[b] == 6) {
                        g_walk_step[b] = 0;
                    }
                    break;
                }
            } else {
                switch (b) {
                case 0:
                    g_walk_x[b] -= 8;
                    g_walk_cel[b] = g_walk0_left[g_walk_step[b]];
                    g_walk_step[b]++;
                    if (g_walk_step[b] == 6) {
                        g_walk_step[b] = 0;
                    }
                    break;
                case 1:
                    g_walk_x[b] -= 2;
                    g_walk_cel[b] = g_walk1_left[g_walk_step[b]];
                    g_walk_step[b]++;
                    if (g_walk_step[b] == 10) {
                        g_walk_step[b] = 0;
                    }
                    break;
                case 2:
                    g_walk_x[b] -= 3;
                    g_walk_cel[b] = g_walk2_left[g_walk_step[b]];
                    g_walk_step[b]++;
                    if (g_walk_step[b] == 12) {
                        g_walk_step[b] = 0;
                    }
                    break;
                case 3:
                    g_walk_x[b] -= 4;
                    g_walk_cel[b] = g_walk3_left[g_walk_step[b]];
                    g_walk_step[b]++;
                    if (g_walk_step[b] == 10) {
                        g_walk_step[b] = 0;
                    }
                    break;
                }
            }
        }
    }
    p = g_ex_spr;
    for (b = 3; b >= 0; b--) {
        if (g_walk_dir[b] && (unsigned)g_walk_cel[b] < *(int *)p) {
            a = *(int *)(p + g_walk_cel[b] * 4 + 4);
            c = g_ex_spr + (unsigned)a / 2 * 2;
            spr_draw(g_walk_x[b], g_walk_y[b], c, 0, 0, g_ex_cip, 0, 0, 0, 0, 0, 0, 0, -1, -1, 0);
        }
    }
    for (b = 0; b < 4; b++) {
        if (g_walk_x[b] >= 730 || g_walk_x[b] <= -100) {
            g_walk_dir[b] = 0;
        }
    }
}
