#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include "c2_int.h"

/* 7 bytes of the module's data; nothing reads them */
static unsigned char putsData[] = { 0x50, 0x73, 0x02, 0x19, 0xb3, 0x5c, 0x41 };

void puts(char *s)
{
    char c;

    if (s == NULL) {
        s = "<NULL>";
    }
    while ((c = *s++) != '\0') {
        _putchar(c);
    }
    _putchar_flash();
}
