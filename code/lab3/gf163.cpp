#include "gf163.h"

gf163Element zero()
{
    gf163Element res = {};
    return res;
}

gf163Element one()
{
    gf163Element res = { {1ULL, 0, 0} };
    return res;
}

gf163Element operator+(const gf163Element& a, const gf163Element& b)
{
    gf163Element res = {};

    for (int i = 0; i < 3; i++)
    {
        res.d[i] = a.d[i] ^ b.d[i];
    }

    return res;
}

static int GetBit(const gf163Element& a, int k)
{
    return (a.d[k / 64] >> (k % 64)) & 1;
}

static void XorShifted(gf163Wide& t, uint64_t T, int s)
{
    int w = s / 64;
    int b = s % 64;

    t.d[w] ^= T << b;

    if (b != 0)
        t.d[w + 1] ^= T >> (64 - b);
}

gf163Element Reduce(gf163Wide t)
{
    for (int i = 5; i >= 2; i--)
    {
        uint64_t T = t.d[i];

        if (T == 0)
            continue;

        t.d[i] = 0;

        int base = 64 * i - M;

        for (int j = 0; j < 4; j++)
            XorShifted(t, T, base + tail[j]);
    }

    gf163Element res = { {t.d[0], t.d[1], t.d[2] & ((1ULL << 35) - 1)} };

    return res;
}


gf163Element operator*(const gf163Element& a, const gf163Element& b)
{
    gf163Wide res = {};

    for (int i = 0; i < M; i++)
    {
        if (GetBit(b, i) == 1)
        {
            for (int j = 0; j < 3; j++)
            {
                XorShifted(res, a.d[j], i + j * 64);
            }
        }
    }

    return Reduce(res);
}


