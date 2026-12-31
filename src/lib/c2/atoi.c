#include <sys/types.h>
#include <ctype.h>
#include <convert.h>

int todigit(int arg0);

/* Skips leading white space, takes any run of '-' signs (each flips the sign), then a
 * radix prefix: "0x"/"0X" for hexadecimal, "0b"/"0B" for binary, any other leading
 * '0' for octal, decimal otherwise. Digits accumulate while todigit() keeps them
 * below the radix; a null pointer reads as 0. */
int atoi(char *s)
{
    int sign = 1;
    unsigned int base = 10;
    int n = 0;
    int d;

    if (s == 0) {
        return 0;
    }
    while (isspace(*s++))
        ;
    s--;
    while (*s == '-') {
        s++;
        sign = -sign;
    }
    if (*s == '0') {
        s++;
        switch (*s) {
        case 'x':
        case 'X':
            s++;
            base = 16;
            break;
        case 'b':
        case 'B':
            s++;
            base = 2;
            break;
        default:
            base = 8;
            break;
        }
    }
    while ((d = todigit(*s++)) < base) {
        n *= base;
        n += d;
    }
    return n * sign;
}

long atol(char *s)
{
    return atoi(s);
}
