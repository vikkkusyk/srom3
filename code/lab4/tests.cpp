#include "gf509.h"
#include "tests.h"
#include <iostream>
#include <string>

using namespace std;

void tests()
{
    gfNBElement a = {};
    gfNBElement b = {};
    gfNBElement c = {};
    gfNBElement d = {};

    fromString("101101", a);
    fromString("110011", b);
    fromString("10101", c);
    fromString("111001", d);

    gfNBElement z = zero();
    gfNBElement o = one();

    initNB();

    cout << "\n===== TESTS =====\n";

    cout << "Addition commutativity: "  << ((a + b) == (b + a)) << endl;

    cout << "Addition associativity: "  << (((a + b) + c) == (a + (b + c))) << endl;

    cout << "Addition with zero: " << ((a + z) == a) << endl;

    cout << "a + a = 0: "  << ((a + a) == z) << endl;

    cout << "Multiplication commutativity: "  << ((a * b) == (b * a)) << endl;

    cout << "Multiplication associativity: "  << (((a * b) * c) == (a * (b * c))) << endl;

    cout << "Distributivity: "  << (((a + b) * c) == ((b * c) + (c * a))) << endl;

    cout << "Multiplication with one: "  << ((a * o) == a) << endl;

    cout << "Multiplication with zero: "  << ((a * z) == z) << endl;

    cout << "Square correctness: " << (square(a) == (a * a)) << endl;

    gfNBElement temp = a;

    for (int i = 0; i < M; i++)
        temp = square(temp);

    cout << "Frobenius identity: "  << (temp == a) << endl;

    cout << "Inverse of a: "  << ((a * inverse(a)) == o) << endl;

    cout << "Inverse of d: "  << ((d * inverse(d)) == o) << endl;

    gfNBElement exponent = {};

    expFromString(string(M, '1'), exponent);

    cout << "Fermat identity for a: "
        << (pow(a, exponent) == o) << endl;

    cout << "Fermat identity for d: "  << (pow(d, exponent) == o) << endl;

    int traceA = trace(a);

    cout << "Trace linearity: "  << (trace(a + b) == (trace(a) ^ trace(b))) << endl;

    cout << "Trace of one: "  << (trace(o) == 1) << endl;

    cout << "============================\n";
}