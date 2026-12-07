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

gfNBElement square(const gfNBElement& a) {
    gfNBElement res = {};

    for (int i = 0; i < M; i++) {
        if (getBit(a, i)) {
            setBit(res, (i + 1) % M);
        }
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
