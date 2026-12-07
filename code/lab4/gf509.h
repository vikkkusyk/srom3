#pragma once

#include <cstdint>
#include <string>

const int M = 509;
const int WORDS = 8;

struct gfNBElement {
    uint64_t d[WORDS];
};

gfNBElement zero();
gfNBElement one();

gfNBElement operator+(const gfNBElement& a,const gfNBElement& b);

gfNBElement square(const gfNBElement& a);

int trace(const gfNBElement& a);

bool operator==(const gfNBElement& a, const gfNBElement& b);

bool operator!=(const gfNBElement& a, const gfNBElement& b);

std::string toString(const gfNBElement& a);

bool fromString(const std::string& s, gfNBElement& a);

