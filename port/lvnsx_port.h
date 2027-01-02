/* What only LVNSX.EXE's port has: the settings (lvnsx_menu.c), reading on and skipping (lvnsx_play.c). */
#ifndef LVNSX_PORT_H
#define LVNSX_PORT_H
#include <SDL.h>
#include <stdint.h>

enum { ACT_OK, ACT_CANCEL, ACT_MENU, ACT_LOG, ACT_AUTO, ACT_HOLD, ACT_SKIP, ACT_COUNT };
typedef struct {
    int bgm, se;            /* 0..100 */
    int auto_ms;            /* 500..5000 */
    int skip_all;           /* skipping: all texts, not only those seen */
    int seen_fast;
    int scale;              /* 0 smooth, 1 sharp, 2 whole multiples */
    int lang;               /* 0 Japanese, 1 English */
    int pad[ACT_COUNT];     /* the button as it is printed on the controller of the Switch */
    int stick, touch;       /* the left stick is the pointer; a finger is the mouse */
} LvConfig;
extern LvConfig cfg;

/* lvnsx_menu.c, called by overlay.c */
void mn_init(const char *save_dir);
void mn_open(void);
void mn_close(void);
int  mn_is_open(void);
void mn_draw(uint32_t *argb);
int  mn_event(const SDL_Event *e);     /* 1: taken */
void mn_tick(void);

/* lvnsx_play.c */
void play_init(const char *save_dir);
void play_flush(void);                 /* writes the list of what has been read */
void play_forget(void);                /* the message on the screen is left unread */
void play_tick(void);
int  play_hook(uint32_t fn);
int  play_auto(void);
void play_set_auto(int on);
void play_hold_skip(int down);
void play_toggle_skip(void);
int  play_stop_skip(void);             /* 1: it was on */
int  play_b_cancels(void);
void play_log(void);
int  play_in_log(void);                /* the messages read before are on the screen */

/* lvnsx_save.c */
int  lv_copy(int from, int to);        /* 1: done */
int  lv_delete(int slot);

/* overlay.c */
void ov_hold(int vk, int down);        /* a key for the program, or the mouse button when the stick is the pointer */
void ov_toggle(void);                  /* the settings: opened, closed */
void ov_stick(float x, float y);       /* the pointer moves, -1..1 */
int  ov_asking(void);                  /* a message box is up */
void ov_ask_key(int vk);

/* win32.c */
void rc_freeze(int on);                /* the screen keeps what it shows */
void rc_drop_click(void);              /* the left button is up again and nobody is told */
#endif
