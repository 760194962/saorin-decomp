#include <windows.h>

// SYMBOL 0x422726 sub_422726
// SYMBOL 0x45A880 g_45a880

int sub_422726();
extern int g_45a880;

// FUNCTION 0x4228EF
int sub_4228ef(void)
{
    switch (g_45a880) {
    case 0:
        return sub_422726(20);
    case 1:
        return sub_422726(21);
    case 2:
        return sub_422726(22);
    case 3:
        return sub_422726(23);
    case 4:
        return sub_422726(24);
    case 5:
        return sub_422726(25);
    case 6:
        return sub_422726(26);
    }
}
