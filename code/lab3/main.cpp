#include <iostream>
#include "gf163.h"
#include "tests.h"
#include "timemeasure.h"
#include <string>

using namespace std;

int main()
{
    gf163Element A = {};
    gf163Element B = {};

    string aStr = "101101001011010010110100101101001011010010110100101101001011010010110100101101001011010010110100";

    string bStr = "110010101100101011001010110010101100101011001010110010101100101011001010110010101100101011001010";

    FromString(aStr, A);
    FromString(bStr, B);

    cout << "A = " << ToString(A) << endl;
    cout << "B = " << ToString(B) << endl;

    cout << "A + B = " << ToString(A + B) << endl;
    cout << "A * B = " << ToString(A * B) << endl; 
    cout << "Square(A) = " << ToString(Square(A)) << endl;
    cout << "Trace(A) = " << Trace(A) << endl;
    cout << "Trace(B) = " << Trace(B) << endl;
    cout << "A^B = " << ToString(Pow(A, B)) << endl;
    cout << "Inverse(A) = " << ToString(Inverse(A)) << endl;
    cout << "Inverse(B) = " << ToString(Inverse(B)) << endl;

    tests();
    timeMeasure();

    return 0;
}

