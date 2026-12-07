#include <iostream>
#include "gf509.h"
#include <string>

using namespace std;

int main()
{
    gfNBElement A = {};
    gfNBElement B = {};

    string aStr = "101101001011010010110100101101001011010010110100101101001011010010110100101101001011010010110100";
    string bStr = "110010101100101011001010110010101100101011001010110010101100101011001010110010101100101011001010";

    fromString(aStr, A);
    fromString(bStr, B);

    cout << "A = " << toString(A) << endl;
    cout << "B = " << toString(B) << endl;

    cout << "A + B = " << toString(A + B) << endl;
    cout << "Square(A) = " << toString(square(A)) << endl;
    cout << "Trace(A) = " << trace(A) << endl;
    cout << "Trace(B) = " << trace(B) << endl;
    
    return 0;
}