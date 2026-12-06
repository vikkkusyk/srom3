#pragma once
#include <cstdint>
#include <string>

const int M = 163;
const int tail[4] = { 7, 6, 3, 0 };

// p(x) = x^163 + x^7 + x^6 + x^3 + 1

struct gf163Element
{
    uint64_t d[3];
};

struct gf163Wide
{
    uint64_t d[6];
};

const gf163Element P = { { (1ULL << 7) | (1ULL << 6) | (1ULL << 3) | 1ULL, 0, 1ULL << 35 } };

gf163Element zero();
gf163Element one();
gf163Element operator+(const gf163Element& a, const gf163Element& b);
gf163Element Reduce(gf163Wide t);
gf163Element operator*(const gf163Element& a, const gf163Element& b);
gf163Element Square(const gf163Element& a);
int Trace(const gf163Element& a);
gf163Element Pow(const gf163Element& a, const gf163Element& n);
gf163Element Inverse(const gf163Element& a);
bool operator==(const gf163Element& a, const gf163Element& b);
bool operator!=(const gf163Element& a, const gf163Element& b);
std::string ToString(const gf163Element& a);
bool FromString(const std::string& s, gf163Element& a);
