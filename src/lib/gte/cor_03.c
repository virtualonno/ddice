/* LIBGTE COR_03: sine of a 4096-per-turn angle, folded into the first quadrant for csincos. */

extern void csincos(long a, long *s, long *c);

inline long csin_1(long a)
{
    long s, c;

    if (a >= 0 && a < 1024) {
        csincos(a, &s, &c);
        return s;
    }
    if (a >= 1024 && a < 2048) {
        csincos(2047 - a, &s, &c);
        return s;
    }
    if (a >= 2048 && a < 3072) {
        csincos(a - 2048, &s, &c);
        return -s;
    }
    if (a >= 3072 && a < 4096) {
        csincos(4095 - a, &s, &c);
        return -s;
    }
}

long csin(long a)
{
    if (a < 0) {
        a = -a;
        a = a % 4096;
        return -csin_1(a);
    }
    a = a % 4096;
    return csin_1(a);
}
