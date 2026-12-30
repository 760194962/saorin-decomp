/* Shared declarations for SIZUKU.EXE (Visual C++ 4.0). */
#include <windows.h>
#include <mmsystem.h>
#include <stdlib.h>

/* CTX(n): n unused declarations ahead of a function; see the LVNS3 notes. */
extern HGLOBAL g_front_buffer;
extern HGLOBAL g_back_buffer;
extern HWND    g_hwnd;
extern RECT    g_dirty_rect;
extern WORD    g_skip;

int   pump_messages(void);
void *mem_lock(HGLOBAL h);
void  mem_unlock(HGLOBAL h);
int   handle_free(HGLOBAL *h);
