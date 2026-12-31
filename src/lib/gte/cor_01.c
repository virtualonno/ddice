/* LIBGTE COR_01: CORDIC sine and cosine, six iterations in 4.12 fixed point. */

long H_cor_tbl[8] = { 511, 302, 159, 81, 41, 20 };

void csincos(long a, long *s, long *c)
{
    long x[8], y[8], z[8];
    int i;

    x[0] = 2487;
    y[0] = 0;
    z[0] = a;
    for (i = 0; i < 6; i++) {
        if (z[i] >= 0) {
            x[i + 1] = x[i] - (y[i] >> i);
            y[i + 1] = y[i] + (x[i] >> i);
            z[i + 1] = z[i] - H_cor_tbl[i];
        } else {
            x[i + 1] = x[i] + (y[i] >> i);
            y[i + 1] = y[i] - (x[i] >> i);
            z[i + 1] = z[i] + H_cor_tbl[i];
        }
    }
    *c = x[6] - ((z[6] * y[6]) >> 12);
    *s = y[6] + ((z[6] * x[6]) >> 12);
}
