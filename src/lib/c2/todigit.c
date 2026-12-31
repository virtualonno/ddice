/* Convert an ASCII decimal or hexadecimal digit character to its numeric value. */
#include <sys/types.h>
#include <ctype.h>

int todigit(int ch)
{
    unsigned char mask;
    int digit;

    mask = (_ctype_ + 1)[ch & 0xff];
    if ((mask & _N) != 0) {
        digit = (signed char)ch - '0';
    } else if ((mask & (_U | _L)) != 0) {
        digit = (signed char)tolower((signed char)ch) - ('a' - 10);
    } else {
        digit = 9999999;
    }
    return digit;
}
