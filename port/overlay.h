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
void ov_tick(void);                    /* now and then: moves the pointer */
void ov_draw(uint32_t *argb);          /* over a copy of the 640x480 picture, never into the game's own */
int  ov_is_open(void);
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
void rc_release_keys(void);
int  rc_menu(void);                    /* the menu bar the game has set: 101 the program, 102 card game, 103 race */
int  rc_menu_checked(int id);
void rc_command(int id);               /* an item of it is chosen */
void rc_apply_video(void);
#define SAVE_FAILED "SAVE FAILED - IS THE CARD FULL?"
FILE *rc_save_open(const char *path, const char *mode);
int  rc_save_close(FILE *f, const char *path);
#endif
