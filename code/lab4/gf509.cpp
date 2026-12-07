#include "gf509.h"
#include <string>

using namespace std;

gfNBElement zero() {
    gfNBElement res = {};
    return res;
}

static void setBit(gfNBElement& a, int i) {
    a.d[i / 64] |= 1ULL << (i % 64);
}

static int getBit(const gfNBElement& a, int i) {
    return (a.d[i / 64] >> (i % 64)) & 1;
}

const int P = 2 * M + 1;

static LRow L[M];

void initNB()
{
    int pow2[M];

    pow2[0] = 1;

    for (int i = 1; i < M; i++)
        pow2[i] = pow2[i - 1] * 2 % P;

    for (int i = 0; i < M; i++)
    {
        L[i].count = 0;

        for (int j = 0; j < M; j++)
        {
            int a = pow2[i];
            int b = pow2[j];

            if ((a + b) % P == 1 || (a - b + P) % P == 1 ||  (b - a + P) % P == 1 || (2 * P - a - b) % P == 1)
            {
                L[i].cols[L[i].count++] = j;
            }
        }
    }
}

gfNBElement one() {
    gfNBElement res = {};

    for (int i = 0; i < M; i++) {
        setBit(res, i);
    }

    return res;
}

gfNBElement operator+(const gfNBElement& a,
    const gfNBElement& b) {
    gfNBElement res = {};

    for (int i = 0; i < WORDS; i++) {
        res.d[i] = a.d[i] ^ b.d[i];
    }

    return res;
}

gfNBElement square(const gfNBElement& a)
{
    gfNBElement res = {};

    for (int i = 0; i < M; i++)
    {
        if (getBit(a, i))
            setBit(res, (i + 1) % M);
    }

    return res;
}

int trace(const gfNBElement& a) {
    int res = 0;

    for (int i = 0; i < M; i++) {
        res ^= getBit(a, i);
    }

    return res;
}

bool operator==(const gfNBElement& a,
    const gfNBElement& b) {
    for (int i = 0; i < WORDS; i++) {
        if (a.d[i] != b.d[i]) {
            return false;
        }
    }

    return true;
}

bool operator!=(const gfNBElement& a,
    const gfNBElement& b) {
    return !(a == b);
}

std::string toString(const gfNBElement& a) {
    std::string s(M, '0');

    for (int i = 0; i < M; i++) {
        if (getBit(a, i)) {
            s[i] = '1';
        }
    }

    return s;
}

bool fromString(const string& s, gfNBElement& a)
{
    if (s.empty() || s.length() > M)
        return false;

    a = {};

    for (int i = 0; i < s.length(); i++)
    {
        if (s[i] != '0' && s[i] != '1')
            return false;

        if (s[i] == '1')
            setBit(a, i);
    }

    return true;
}

static gfNBElement rotl1(const gfNBElement& a)
{
    gfNBElement res = {};

    for (int i = 0; i < M; i++)
    {
        if (getBit(a, (i + 1) % M))
            setBit(res, i);
    }

    return res;
}

gfNBElement operator*(const gfNBElement& a,  const gfNBElement& b)
{
    gfNBElement res = zero();

    gfNBElement u = a;
    gfNBElement v = b;

    for (int i = 0; i < M; i++)
    {
        int z = 0;

        for (int r = 0; r < M; r++)
        {
            if (getBit(u, r))
            {
                for (int k = 0; k < L[r].count; k++)
                {
                    z ^= getBit(v, L[r].cols[k]);
                }
            }
        }

        if (z)
            setBit(res, i);

        u = rotl1(u);
        v = rotl1(v);
    }

    return res;
}

bool expFromString(const std::string& s, gfNBElement& n)
{
    return fromString(std::string(s.rbegin(), s.rend()), n);
}

gfNBElement pow(const gfNBElement& a, const gfNBElement& n)
{
    gfNBElement res = one();

    for (int i = M - 1; i >= 0; i--)
    {
        res = square(res);

        if (getBit(n, i) == 1)
        {
            res = res * a;
        }
    }

    return res;
}

gfNBElement inverse(const gfNBElement& a)
{
    const int n = M - 1;

    int top = 0;

    while ((n >> (top + 1)) != 0)
        top++;

    gfNBElement b = a;
    int k = 1;

    for (int i = top - 1; i >= 0; i--)
    {
        gfNBElement t = b;

        for (int j = 0; j < k; j++)
            t = square(t);

        b = t * b;
        k *= 2;

        if ((n >> i) & 1)
        {
            b = square(b) * a;
            k += 1;
        }
    }

    return square(b);
}
