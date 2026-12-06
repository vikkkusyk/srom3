#include "timemeasure.h"
#include "gf163.h"
#include <iostream>
#include <chrono>
#include <iomanip>

using namespace std;
using namespace chrono;

void timeMeasure()
{
    gf163Element a, b, n;

    FromString("101101101101", a);
    FromString("110011001011", b);
    FromString("10101", n);

    const int repeat = 1000;
    volatile uint64_t dummy = 0;

    cout << "\n===== TIME MEASURE =====\n";
    cout << fixed << setprecision(2);

    auto start = steady_clock::now();

    for (int i = 0; i < repeat; i++)
        dummy = dummy + (a + b).d[0];

    auto end = steady_clock::now();

    cout << "Addition: " << duration<double, nano>(end - start).count() / repeat << " ns\n";


    start = steady_clock::now();

    for (int i = 0; i < repeat; i++)
        dummy = dummy + (a * b).d[0];

    end = steady_clock::now();

    cout << "Multiplication: "  << duration<double, nano>(end - start).count() / repeat << " ns\n";


    start = steady_clock::now();

    for (int i = 0; i < repeat; i++)
        dummy = dummy + Square(a).d[0];

    end = steady_clock::now();

    cout << "Square: " << duration<double, nano>(end - start).count() / repeat  << " ns\n";


    start = steady_clock::now();

    for (int i = 0; i < repeat; i++)
        dummy = dummy + Pow(a, n).d[0];

    end = steady_clock::now();

    cout << "Power: "  << duration<double, nano>(end - start).count() / repeat << " ns\n";


    start = steady_clock::now();

    for (int i = 0; i < repeat; i++)
        dummy = dummy + Trace(a);

    end = steady_clock::now();

    cout << "Trace: " << duration<double, nano>(end - start).count() / repeat << " ns\n";


    start = steady_clock::now();

    for (int i = 0; i < repeat; i++)
        dummy = dummy + Inverse(a).d[0];

    end = steady_clock::now();

    cout << "Inverse: "  << duration<double, nano>(end - start).count() / repeat  << " ns\n";

    cout << "============================\n";
}