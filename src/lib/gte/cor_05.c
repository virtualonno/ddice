/* LIBGTE COR_05: square root by hyperbolic CORDIC.
 * csqrt_1 starts from x = a + K, y = a - K and drives y to zero; x then holds
 * the scaled root. Hyperbolic CORDIC only converges when step 4 runs twice,
 * so step `rep` repeats in place before producing step 5. */

extern long Lzc(long a);

long csqrt_1(long a)
{
    long x[8], y[8];
    long tx;
    int rep;
    int i;

    x[1] = a + 0x5d50ad;
    y[1] = a - 0x5d50ad;
    for (i = 1, rep = 4; i < 7; i++) {
        if (i != rep) {
            if (y[i] >= 0) {
                x[i + 1] = x[i] - (y[i] >> i);
                y[i + 1] = y[i] - (x[i] >> i);
            } else {
                x[i + 1] = x[i] + (y[i] >> i);
                y[i + 1] = y[i] + (x[i] >> i);
            }
        } else {
            if (y[4] >= 0) {
                tx = x[4];
                x[4] = tx - (y[4] >> 4);
                y[4] = y[4] - (tx >> 4);
                if (y[4] >= 0) {
                    x[5] = x[4] - (y[4] >> 4);
                    y[5] = y[4] - (x[4] >> 4);
                } else {
                    x[5] = x[4] + (y[4] >> 4);
                    y[5] = y[4] + (x[4] >> 4);
                }
            } else {
                tx = x[4];
                x[4] = tx + (y[4] >> 4);
                y[4] = y[4] + (tx >> 4);
                if (y[4] >= 0) {
                    x[5] = x[4] - (y[4] >> 4);
                    y[5] = y[4] - (x[4] >> 4);
                } else {
                    x[5] = x[4] + (y[4] >> 4);
                    y[5] = y[4] + (x[4] >> 4);
                }
            }
        }
    }
    return x[7];
}

long csqrt(long a)
{
    long n, s, b, r;

    if (a == 0)
        return 0;
    n = 8 - Lzc(a);
    if (n >= 0) {
        s = n >> 1;
        b = a >> (s * 2);
    } else {
        s = (n >> 1) + 1;
        b = a << -(s * 2);
    }
    s -= 6;
    if (s < 0)
        r = csqrt_1(b) >> -s;
    else
        r = csqrt_1(b) << s;
    return r;
}
