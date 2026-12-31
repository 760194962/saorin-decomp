/* The unused declarations only set the numbers the compiler gives to mciSendCommand, g_hwnd and g_cd_dev: they decide the order
 * in which the three are loaded. Those of the first line have to stand before windows.h. */
extern int pad0, pad1, pad2, pad3, pad4, pad5, pad6, pad7, pad8, pad9, pad10, pad11, pad12, pad13;
#include <windows.h>
#include <mmsystem.h>
extern int gap0, gap1, gap2, gap3, gap4, gap5, gap6, gap7, gap8, gap9, gap10, gap11, gap12, gap13, gap14, gap15, gap16, gap17, gap18, gap19, gap20, gap21, gap22, gap23;
#include "match.h"
#include "state.h"

extern int   g_cd_mode, g_cd_state;
extern MCIDEVICEID g_cd_dev;
extern WORD  g_cd_loop, g_music_on;

void cd_stop(void);
void wait_ticks(short n);

/* Waits for the end of the music, then stops the CD */
// FUNCTION 0x40B050
void cd_wait_end(void)
{
    MCI_STATUS_PARMS st;
    char             unused[16];

    if (g_cd_mode != 1)
        return;
    if (g_cd_state == 4 && g_music_on == 1 && g_state.cd_no != 0xFF && g_cd_loop == 0) {
        for (;;) {
            st.dwCallback = (DWORD)g_hwnd;
            st.dwItem = MCI_STATUS_MODE;
            mciSendCommand(g_cd_dev, MCI_STATUS, MCI_STATUS_ITEM, (DWORD)&st);
            if (st.dwReturn == MCI_MODE_STOP)
                break;
            wait_ticks(60);
        }
    }
    cd_stop();
}
