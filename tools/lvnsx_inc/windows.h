/* What tools/port.py --lvnsx reads in place of the Windows headers: the types the sources of lvnsx/match use, laid
 * out as Visual C++ 4.1 lays them out on a 32-bit machine, and the values of the constants.  Handles are numbers. */
#ifndef LVNSX_WINDOWS_H
#define LVNSX_WINDOWS_H
typedef unsigned long DWORD; typedef unsigned int UINT; typedef unsigned short WORD; typedef unsigned char BYTE;
typedef long LONG; typedef int BOOL; typedef int HFILE; typedef unsigned int MCIDEVICEID; typedef unsigned int size_t;
typedef unsigned int HGLOBAL, HLOCAL, HWND, HDC, HGDIOBJ, HFONT, HMENU, HANDLE, HINSTANCE, HPALETTE, HWAVEOUT, HBRUSH,
                     HICON, HCURSOR, HBITMAP, HPEN, ATOM;
typedef unsigned int WPARAM; typedef long LPARAM; typedef long LRESULT;
typedef char *LPSTR; typedef const char *LPCSTR; typedef void *LPVOID; typedef BYTE *LPBYTE; typedef DWORD *LPDWORD;
typedef unsigned int WNDPROC, WNDENUMPROC, DLGPROC, TIMERPROC, FARPROC;
#define CALLBACK
#define WINAPI
#define APIENTRY
#define PASCAL
#define __stdcall
#define __cdecl
#define volatile
#define const
#define TRUE 1
#define FALSE 0
#define NULL 0
#define LOWORD(l) ((WORD)(l))
#define HIWORD(l) ((WORD)(((DWORD)(l) >> 16) & 0xFFFF))
#define LOBYTE(w) ((BYTE)(w))
#define HIBYTE(w) ((BYTE)(((WORD)(w) >> 8) & 0xFF))
#define MAKELONG(a, b) ((LONG)(((WORD)(a)) | ((DWORD)((WORD)(b))) << 16))
#define MAKEWORD(a, b) ((WORD)(((BYTE)(a)) | ((WORD)((BYTE)(b))) << 8))
#define RGB(r, g, b) ((DWORD)(((BYTE)(r) | ((WORD)((BYTE)(g)) << 8)) | (((DWORD)(BYTE)(b)) << 16)))
#define PALETTERGB(r, g, b) (0x02000000 | RGB(r, g, b))
#define PALETTEINDEX(i) ((DWORD)(0x01000000 | (DWORD)(WORD)(i)))
#define MAKEINTRESOURCE(i) ((LPSTR)((DWORD)((WORD)(i))))
#define max(a, b) (((a) > (b)) ? (a) : (b))
#define min(a, b) (((a) < (b)) ? (a) : (b))
#define CreateWindow(a, b, c, d, e, f, g, h, i, j, k) CreateWindowExA(0, a, b, c, d, e, f, g, h, i, j, k)
#define DialogBox(a, b, c, d) DialogBoxParamA(a, b, c, d, 0)
#define MCI_MSF_MINUTE(msf) ((BYTE)(msf))
#define MCI_MSF_SECOND(msf) ((BYTE)(((WORD)(msf)) >> 8))
#define MCI_MSF_FRAME(msf) ((BYTE)((msf) >> 16))
#define MCI_MAKE_TMSF(t, m, s, f) ((DWORD)(((BYTE)(t) | ((WORD)(m) << 8)) | (((DWORD)(BYTE)(s) | ((WORD)(f) << 8)) << 16)))

typedef struct { LONG left, top, right, bottom; } RECT;
typedef struct { LONG x, y; } POINT;
typedef struct { HWND hwnd; UINT message; WPARAM wParam; LPARAM lParam; DWORD time; POINT pt; } MSG;
typedef struct { HDC hdc; BOOL fErase; RECT rcPaint; BOOL fRestore, fIncUpdate; BYTE rgbReserved[32]; } PAINTSTRUCT;
typedef struct { UINT cbSize, style; WNDPROC lpfnWndProc; int cbClsExtra, cbWndExtra; HINSTANCE hInstance; HICON hIcon;
  HCURSOR hCursor; HBRUSH hbrBackground; LPCSTR lpszMenuName, lpszClassName; HICON hIconSm; } WNDCLASSEX;
typedef struct { UINT style; WNDPROC lpfnWndProc; int cbClsExtra, cbWndExtra; HINSTANCE hInstance; HICON hIcon;
  HCURSOR hCursor; HBRUSH hbrBackground; LPCSTR lpszMenuName, lpszClassName; } WNDCLASS;
typedef struct { BYTE dmDeviceName[32]; WORD dmSpecVersion, dmDriverVersion, dmSize, dmDriverExtra; DWORD dmFields;
  short dmOrientation, dmPaperSize, dmPaperLength, dmPaperWidth, dmScale, dmCopies, dmDefaultSource, dmPrintQuality,
  dmColor, dmDuplex, dmYResolution, dmTTOption, dmCollate; BYTE dmFormName[32]; WORD dmLogPixels;
  DWORD dmBitsPerPel, dmPelsWidth, dmPelsHeight, dmDisplayFlags, dmDisplayFrequency, dmICMMethod, dmICMIntent,
  dmMediaType, dmDitherType, dmReserved1, dmReserved2; } DEVMODE;
typedef struct { DWORD biSize; LONG biWidth, biHeight; WORD biPlanes, biBitCount; DWORD biCompression, biSizeImage;
  LONG biXPelsPerMeter, biYPelsPerMeter; DWORD biClrUsed, biClrImportant; } BITMAPINFOHEADER;
typedef struct { BYTE rgbBlue, rgbGreen, rgbRed, rgbReserved; } RGBQUAD;
typedef struct { BITMAPINFOHEADER bmiHeader; RGBQUAD bmiColors[1]; } BITMAPINFO;
typedef struct { BYTE peRed, peGreen, peBlue, peFlags; } PALETTEENTRY;
typedef struct { WORD palVersion, palNumEntries; PALETTEENTRY palPalEntry[1]; } LOGPALETTE;
typedef struct { BYTE cBytes, fFixedDisk; WORD nErrCode, Reserved1, Reserved2; char szPathName[128]; } OFSTRUCT;
typedef struct { WORD wYear, wMonth, wDayOfWeek, wDay, wHour, wMinute, wSecond, wMilliseconds; } SYSTEMTIME;
typedef BITMAPINFO *LPBITMAPINFO; typedef BITMAPINFOHEADER *LPBITMAPINFOHEADER; typedef RECT *LPRECT;
typedef PALETTEENTRY *LPPALETTEENTRY; typedef LOGPALETTE *LPLOGPALETTE; typedef MSG *LPMSG; typedef POINT *LPPOINT;

typedef struct { WORD wMid, wPid; UINT vDriverVersion; char szPname[32]; WORD wTechnology, wReserved1; DWORD dwSupport; } AUXCAPS;
typedef struct { WORD wFormatTag, nChannels; DWORD nSamplesPerSec, nAvgBytesPerSec; WORD nBlockAlign, wBitsPerSample, cbSize; } WAVEFORMATEX;
typedef struct { WORD wFormatTag, nChannels; DWORD nSamplesPerSec, nAvgBytesPerSec; WORD nBlockAlign; } WAVEFORMAT;
typedef struct { WAVEFORMAT wf; WORD wBitsPerSample; } PCMWAVEFORMAT;
typedef struct wavehdr_tag { LPSTR lpData; DWORD dwBufferLength, dwBytesRecorded, dwUser, dwFlags, dwLoops;
  struct wavehdr_tag *lpNext; DWORD reserved; } WAVEHDR;
typedef WAVEHDR *LPWAVEHDR;
typedef struct { DWORD dwCallback; } MCI_GENERIC_PARMS;
typedef struct { DWORD dwCallback; MCIDEVICEID wDeviceID; LPCSTR lpstrDeviceType, lpstrElementName, lpstrAlias; } MCI_OPEN_PARMS;
typedef struct { DWORD dwCallback, dwFrom, dwTo; } MCI_PLAY_PARMS;
typedef struct { DWORD dwCallback, dwTo; } MCI_SEEK_PARMS;
typedef struct { DWORD dwCallback, dwTimeFormat, dwAudio; } MCI_SET_PARMS;
typedef struct { DWORD dwCallback, dwReturn, dwItem, dwTrack; } MCI_STATUS_PARMS;

#define AUXCAPS_LRVOLUME 0x2
#define AUXCAPS_VOLUME 0x1
#define BITSPIXEL 0xC
#define BI_RGB 0x0
#define BLACKNESS 0x42
#define BM_GETCHECK 0xF0
#define BM_SETCHECK 0xF1
#define CALLBACK_WINDOW 0x10000
#define CDS_TEST 0x2
#define CDS_UPDATEREGISTRY 0x1
#define DIB_PAL_COLORS 0x1
#define DISP_CHANGE_RESTART 0x1
#define DISP_CHANGE_SUCCESSFUL 0x0
#define DM_BITSPERPEL 0x40000
#define DM_PELSHEIGHT 0x100000
#define DM_PELSWIDTH 0x80000
#define EWX_REBOOT 0x2
#define HFILE_ERROR 0xFFFFFFFF
#define HTCLIENT 0x1
#define HTMENU 0x5
#define HWND_NOTOPMOST 0xFFFFFFFE
#define HWND_TOPMOST 0xFFFFFFFF
#define IDCANCEL 0x2
#define IDOK 0x1
#define INFINITE 0xFFFFFFFF
#define LMEM_MOVEABLE 0x2
#define MB_ICONHAND 0x10
#define MB_ICONINFORMATION 0x40
#define MB_ICONQUESTION 0x20
#define MB_ICONSTOP 0x10
#define MB_OKCANCEL 0x1
#define MCI_CLOSE 0x804
#define MCI_FORMAT_MSF 0x2
#define MCI_FORMAT_TMSF 0xA
#define MCI_FROM 0x4
#define MCI_MODE_STOP 0x20D
#define MCI_NOTIFY 0x1
#define MCI_OPEN 0x803
#define MCI_OPEN_TYPE 0x2000
#define MCI_PLAY 0x806
#define MCI_SEEK 0x807
#define MCI_SET 0x80D
#define MCI_SET_TIME_FORMAT 0x400
#define MCI_STATUS 0x814
#define MCI_STATUS_ITEM 0x100
#define MCI_STATUS_LENGTH 0x1
#define MCI_STATUS_MODE 0x4
#define MCI_STOP 0x808
#define MCI_TO 0x8
#define MCI_TRACK 0x10
#define MF_CHECKED 0x8
#define MF_DISABLED 0x2
#define MF_ENABLED 0x0
#define MF_GRAYED 0x1
#define MF_UNCHECKED 0x0
#define MM_WOM_DONE 0x3BD
#define NULL_BRUSH 0x5
#define OF_CREATE 0x1000
#define OF_READ 0x0
#define PC_RESERVED 0x1
#define PM_NOREMOVE 0x0
#define PM_REMOVE 0x1
#define SC_CLOSE 0xF060
#define SM_CXFIXEDFRAME 0x7
#define SM_CXSCREEN 0x0
#define SM_CYCAPTION 0x4
#define SM_CYFIXEDFRAME 0x8
#define SM_CYMENU 0xF
#define SM_CYSCREEN 0x1
#define SRCCOPY 0xCC0020
#define SWP_NOMOVE 0x2
#define SWP_NOSIZE 0x1
#define SW_RESTORE 0x9
#define SW_SHOWNORMAL 0x1
#define VK_DOWN 0x28
#define VK_ESCAPE 0x1B
#define VK_HOME 0x24
#define VK_LEFT 0x25
#define VK_RETURN 0xD
#define VK_RIGHT 0x27
#define VK_SPACE 0x20
#define VK_UP 0x26
#define WAVE_FORMAT_PCM 0x1
#define WHDR_BEGINLOOP 0x4
#define WHDR_ENDLOOP 0x8
#define WM_ACTIVATE 0x6
#define WM_ACTIVATEAPP 0x1C
#define WM_COMMAND 0x111
#define WM_CREATE 0x1
#define WM_DESTROY 0x2
#define WM_DISPLAYCHANGE 0x7E
#define WM_INITDIALOG 0x110
#define WM_LBUTTONUP 0x202
#define WM_MENUSELECT 0x11F
#define WM_MOUSEMOVE 0x200
#define WM_NCHITTEST 0x84
#define WM_NCPAINT 0x85
#define WM_PAINT 0xF
#define WM_PALETTECHANGED 0x311
#define WM_QUERYNEWPALETTE 0x30F
#define WM_QUIT 0x12
#define WM_RBUTTONUP 0x205
#define WM_SIZE 0x5
#define WM_SYSCOMMAND 0x112
#define WM_TIMER 0x113
#define WM_USER 0x400
#define WS_CAPTION 0xC00000
#define WS_MAXIMIZEBOX 0x10000
#define WS_MINIMIZEBOX 0x20000
#define WS_POPUP 0x80000000
#define WS_SYSMENU 0x80000
#define WS_VISIBLE 0x10000000
#endif
