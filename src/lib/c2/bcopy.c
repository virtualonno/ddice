/* Copy len bytes from src to dst, returning src (or NULL when src is NULL). */
#include <memory.h>

void *bcopy(unsigned char *src, unsigned char *dst, int len)
{
    unsigned char *ret;

    if (src == (unsigned char *)0) {
        return (void *)0;
    }
    ret = src;
    while (len > 0) {
        *dst++ = *src++;
        len--;
    }
    return ret;
}
