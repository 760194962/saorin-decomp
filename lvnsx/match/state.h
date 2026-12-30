/* Everything that goes into a save file: 4206 bytes at 0x4193C0.  0x41A440 (g_keep_b) and 0x41B4B0 (g_kept)
 * are copies with the same layout; g_keep_b is the state at the start of the message on screen.  The names are those of the same members in SIZUKU.EXE
 * (lvns1-decomp); the members without a name are not worked out yet. */
typedef struct { BYTE scn, msg; } LogEntry;

typedef struct {
    BYTE     a0[37];
    BYTE     chr2_r, chr2_c, chr2_l;   /* 0x4193E5: the order (0-2) in which the three are drawn */
    WORD     a44;               /* 0x4193E8 */
    BYTE     scn_no;            /* 0x4193EA */
    BYTE     cd_no;             /* 0x4193EB */
    BYTE     se_no;
    BYTE     se_playing;
    WORD     se_loops;          /* 0x4193EE */
    WORD     se_param;
    BYTE     a54;               /* 0x4193F2 */
    BYTE     bg_no;             /* 0x4193F3 */
    BYTE     a56;               /* 0x4193F4 */
    BYTE     cg_no;
    BYTE     chr_r, chr_c, chr_l;   /* 0x4193F6 */
    BYTE     effect_no;         /* 0x4193F9: started again by effect_start() after a load */
    WORD     sum;               /* 0x4193FA */
    BYTE     flags[128];        /* 0x4193FC */
    WORD     text_off;          /* 0x41947C: where the text on screen starts in the scenario */
    WORD     menu_x, menu_y;    /* 0x41947E */
    WORD     col, shadow;       /* 0x419482 */
    BYTE     a172[2];
    WORD     log_count;         /* 0x419488 */
    WORD     a176;
    LogEntry log[2000];         /* 0x41948C */
    BYTE     a4178;             /* 0x41A42C */
    BYTE     key;
} State;

extern State g_state;           /* 0x4193C0 */
