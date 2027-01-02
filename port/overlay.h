/* The controller, the pointer and the menu of the port (overlay.c), and what they use of win32.c. */
#ifndef OVERLAY_H
#define OVERLAY_H
#include <SDL.h>
#include <stdint.h>
#include <stdio.h>

int  ov_event(const SDL_Event *e);     /* every SDL event goes here first; 1: taken, the game does not see it */
void ov_init(const char *save_dir);     /* what the menu kept; the fonts are known by then */
void ov_ask(const char *sjis, int buttons, int yes_no);   /* a message box: OK (and cancel) */
int  ov_answer(void);                  /* the button chosen, 0 or 1; -1 while there is none */
void ov_ask_close(void);
int  ov_vk_of_button(int b);           /* a controller's button as the key it stands for, or 0 */
void ov_tick(void);                    /* now and then: moves the pointer */
void ov_draw(uint32_t *argb);          /* over a copy of the 640x480 picture, never into the game's own */
int  ov_is_open(void);
void ov_cursor(const unsigned char *pix, int hot_x, int hot_y);   /* the program's own pointer, 32x32: 0 clear, 1 black, 2 white */
int  ov_cursor_active(void);           /* the stick is the pointer: keep repainting */
void ov_notice(const char *utf8);      /* a line at the top of the picture for a few seconds */
int  ov_notice_active(void);
int  ov_scale_mode(void);              /* 0 smooth, 1 sharp, 2 whole multiples */

/* win32.c */
void rc_vk(int vk, int down);          /* a key as the game hears it */
void rc_rclick(int down);              /* the mouse buttons, where the pointer is */
void rc_lclick(int down);
void rc_mouse_move(int x, int y);
void rc_mouse_get(int *x, int *y);
void rc_mouse_at(int wx, int wy, int *x, int *y);   /* window to game coordinates */
uint32_t rc_ticks(void);                /* SDL_GetTicks and SDL_Delay, or the clock of RC_VCLOCK */
void rc_delay(uint32_t ms);
void rc_release_keys(void);
int  rc_menu(void);                    /* the menu bar the game has set: 101 the program, 102 card game, 103 race */
int  rc_menu_checked(int id);
void rc_command(int id);               /* an item of it is chosen */
void rc_apply_video(void);
void rc_poke(void);                    /* SAORIN.EXE: pokes the other player of the card game */
/* for launcher.c, before the game runs */
void rc_picture(const uint32_t *argb);  /* 640 x SCR_H, shown at once */
void rc_script(void);                  /* RC_KEYS and RC_SHOTS (testing) */
void rc_close(void);                   /* the window was closed */
int  rc_closing(void);
#ifdef LVNSX
/* lvnsx_save.c: saved games, slots 1..LV_SLOTS */
#define LV_SLOTS 3      /* as many as Kizuato has, and as its screen holds */
void lv_init(const char *save_dir);
int  lv_slot(int slot, char *out, size_t cap);   /* 1 and when it was saved, 0 if there is none */
int  lv_playing(void);                 /* the story runs: a load leaves it */
int  lv_can_save(void);
int  lv_can_load(void);
int  lv_save(int slot);
void lv_load(int slot);                /* done as soon as the program comes to a place where it can */
void lv_poll(void);
void lv_call(uint32_t fn, uint32_t a, uint32_t b);   /* a function of the program, from inside its call to Windows */
void rc_press(int button, int x, int y);   /* win32.c: a press of the mouse as the program hears it; x < 0: where it is */
#endif
#define SAVE_FAILED "SAVE FAILED - IS THE CARD FULL?"
FILE *rc_save_open(const char *path, const char *mode);
int  rc_save_close(FILE *f, const char *path);
#endif
