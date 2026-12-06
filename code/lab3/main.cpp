#include <iostream>
#include "gf163.h"

using namespace std;

int main()
{
    gf163Element z = zero();
    gf163Element o = one();
    gf163Element a = { {8, 0, 0} };
    gf163Element b = { {9, 0, 0} };
    gf163Element c = a + b;
    gf163Element x = { {2, 0, 0} };
    gf163Element y = { {3, 0, 0} };
    gf163Element f = x * y;

    cout << "Zero: " << z.d[0] << " " << z.d[1] << " " << z.d[2] << endl;
    cout << "One: " << o.d[0] << " " << o.d[1] << " " << o.d[2] << endl;
    cout << "A + B: " << c.d[0] << " " << c.d[1] << " " << c.d[2] << endl;
    cout << "A * B: " << f.d[0] << " " << f.d[1] << " " << f.d[2] << endl;

    return 0;
}

