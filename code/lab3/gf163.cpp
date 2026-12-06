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
    for (int i = 5; i >= 3; i--)
    {
        uint64_t T = t.d[i];

        if (T == 0)
            continue;

        t.d[i] = 0;

        int base = 64 * i - M;

        for (int j = 0; j < 4; j++)
            XorShifted(t, T, base + tail[j]);
    }

    uint64_t T = t.d[2] >> 35;

    t.d[2] &= (1ULL << 35) - 1;

    for (int j = 0; j < 4; j++)
        XorShifted(t, T, tail[j]);

    gf163Element res = { {t.d[0], t.d[1], t.d[2]} };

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


gf163Element Square(const gf163Element& a)
{
    gf163Wide w = {};

    for (int i = 0; i < M; i++)
    {
        if (GetBit(a, i) == 1)
        {
            int pos = 2 * i;
            w.d[pos / 64] |= 1ULL << (pos % 64);
        }
    }

    return Reduce(w);
}


int Trace(const gf163Element& a)
{
    gf163Element t = a;
    gf163Element sum = a;

    for (int i = 1; i < M; i++)
    {
        t = Square(t);
        sum = sum + t;
    }

    return (int)sum.d[0];
}


gf163Element Pow(const gf163Element& a, const gf163Element& n)
{
    gf163Element res = one();

    for (int i = M - 1; i >= 0; i--)
    {
        res = Square(res);

        if (GetBit(n, i) == 1)
        {
            res = res * a;
        }
    }

    return res;
}

gf163Element Inverse(const gf163Element& a)
{
    gf163Element b = a;
    int k = 1;

    for (int i = 6; i >= 0; i--)
    {
        gf163Element temp = b;

        for (int j = 0; j < k; j++)
            temp = Square(temp);

        b = temp * b;

        k = 2 * k;

        if ((162 >> i) & 1)
        {
            b = Square(b);
            b = b * a;
            k++;
        }
    }

    return Square(b);
}


std::string ToString(const gf163Element& a)
{
    std::string s;

    for (int i = M - 1; i >= 0; i--)
    {
        if (GetBit(a, i) == 1)
            s += '1';
        else if (!s.empty())
            s += '0';
    }

    if (s.empty())
        return "0";

    return s;
}

bool FromString(const std::string& s, gf163Element& a)
{
    if (s.empty() || s.size() > M)
        return false;

    gf163Element res = {};

    for (int k = 0; k < s.size(); k++)
    {
        char ch = s[s.size() - 1 - k];

        if (ch == '1')
            res.d[k / 64] |= 1ULL << (k % 64);
        else if (ch != '0')
            return false;
    }

    a = res;
    return true;
}

bool operator==(const gf163Element& a, const gf163Element& b)
{
    for (int i = 0; i < 3; i++)
    {
        if (a.d[i] != b.d[i])
            return false;
    }

    return true;
}

bool operator!=(const gf163Element& a, const gf163Element& b)
{
    return !(a == b);
}

