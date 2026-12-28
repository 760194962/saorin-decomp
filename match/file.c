#include <windows.h>

// SYMBOL 0x41F7D0 str_printf
void str_printf(char *dst, char *format, ...);

// FUNCTION 0x401F50
void path_set_ext(char *path, char *ext)
{
    int i;

    i = 0;
    while (1) {
        if (path[i] == '.')
            break;
        if (path[i] == 0)
            break;
        i++;
    }
    str_printf(path + i, ".%s", ext);
}

// FUNCTION 0x402156
void file_create(char *name)
{
    OFSTRUCT of;

    OpenFile(name, &of, OF_CREATE);
}

// FUNCTION 0x40217D
void file_delete(char *name)
{
    OFSTRUCT of;

    OpenFile(name, &of, OF_DELETE);
}

// FUNCTION 0x402489
int file_size(char *name)
{
    int      size = -1;
    OFSTRUCT of;
    HFILE    file;

    file = OpenFile(name, &of, OF_READ);
    if (file != HFILE_ERROR) {
        size = _llseek(file, 0, 2);
        _lclose(file);
    }
    return size;
}
