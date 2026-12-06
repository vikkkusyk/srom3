#include "tests.h"
#include <iostream>

using namespace std;

void tests()
{
    gf163Element a, b, c, d;

    FromString("101101", a);
    FromString("110011", b);
    FromString("10101", c);
    FromString("111001", d);

    gf163Element z = zero();
    gf163Element o = one();

    cout << "\n===== TESTS =====\n";

    cout << "Addition commutativity: " << ((a + b) == (b + a)) << endl;

    cout << "Addition associativity: "  << (((a + b) + c) == (a + (b + c))) << endl;

    cout << "Distributivity: "  << (((a + b) * c) == ((a * c) + (b * c))) << endl;

    cout << "Multiplication commutativity: "  << ((a * b) == (b * a)) << endl;

    cout << "Multiplication associativity: "  << (((a * b) * c) == (a * (b * c))) << endl;

    cout << "Addition with zero: "  << ((a + z) == a) << endl;

    cout << "Multiplication with one: "  << ((a * o) == a) << endl;

    cout << "a + a = 0: "  << ((a + a) == z) << endl;

    cout << "a * 0 = 0: " << ((a * z) == z) << endl;

    cout << "Square: " << (Square(a) == (a * a)) << endl;

    gf163Element temp = a;

    for (int i = 0; i < M; i++)
        temp = Square(temp);

    cout << "Frobenius identity: " << (temp == a) << endl;

    cout << "Inverse: " << ((a * Inverse(a)) == o) << endl;

    gf163Element power = a;

    for (int i = 1; i < M; i++)
        power = Square(power) * a;

    cout << "Fermat identity: "  << (power == o) << endl;

    int trace = Trace(a);

    cout << "Trace correctness: " << (trace == 0 || trace == 1) << endl;

    cout << "Second inverse: " << ((d * Inverse(d)) == o) << endl;

    gf163Element powerD = d;

    for (int i = 1; i < M; i++)
        powerD = Square(powerD) * d;

    cout << "Fermat identity for d: "  << (powerD == o) << endl;

    cout << "Trace linearity: " << (Trace(a + b) == (Trace(a) ^ Trace(b))) << endl;

    cout << "======================\n";
}