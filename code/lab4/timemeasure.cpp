#include "timemeasure.h"
#include "gf509.h"
#include <iostream>
#include <chrono>
#include <iomanip>

using namespace std;
using namespace chrono;

void timeMeasure()
{
    initNB();

    gfNBElement a = {};
    gfNBElement b = {};
    gfNBElement n = {};

    fromString("101101101101", a);
    fromString("110011001011", b);
    fromString("10101", n);

    const int repeat = 1000;
    const int repeat1 = 10;

    volatile uint64_t dummy = 0;

    cout << "\n===== TIME MEASURE =====\n";
    cout << fixed << setprecision(2);

    auto start = steady_clock::now();

    for (int i = 0; i < repeat; i++)
        dummy = dummy + (a + b).d[0];

    auto end = steady_clock::now();

    cout << "Addition: "  << duration<double, nano>(end - start).count() / repeat  << " ns\n";


    start = steady_clock::now();

    for (int i = 0; i < repeat1; i++)
        dummy = dummy + (a * b).d[0];

    end = steady_clock::now();

    cout << "Multiplication: "  << duration<double, nano>(end - start).count() / repeat1  << " ns\n";


    start = steady_clock::now();

    for (int i = 0; i < repeat; i++)
        dummy = dummy + square(a).d[0];

    end = steady_clock::now();

    cout << "Square: "  << duration<double, nano>(end - start).count() / repeat << " ns\n";


    start = steady_clock::now();

    for (int i = 0; i < repeat1; i++)
        dummy = dummy + pow(a, n).d[0];

    end = steady_clock::now();

    cout << "Power: "  << duration<double, nano>(end - start).count() / repeat1 << " ns\n";


    start = steady_clock::now();

    for (int i = 0; i < repeat; i++)
        dummy = dummy + trace(a);

    end = steady_clock::now();

    cout << "Trace: " << duration<double, nano>(end - start).count() / repeat << " ns\n";


    start = steady_clock::now();

    for (int i = 0; i < repeat1; i++)
        dummy = dummy + inverse(a).d[0];

    end = steady_clock::now();

    cout << "Inverse: " << duration<double, nano>(end - start).count() / repeat1  << " ns\n";

    cout << "============================\n";
}
