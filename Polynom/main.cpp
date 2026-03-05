#include <iostream>
#include "TMonom.cpp"

int main()
{
    TMonom A;
    TMonom B(3);
    TMonom C = { 1, 2, 3 }; // 1 * x^1 + y^2 * z^3
    TMonom D = { { 1, 2, 3 }, 5 }; // 5 * x^1 + y^2 * z^3

    TMonom E({ 1, 2, 3 }); // 1 * x^1 + y^2 * z^3
    TMonom F({ 1, 2, 3 }, 5); // 5 * x^1 + y^2 * z^3

    TMonom AB = A + B;

    TMonom CD = C + D;

    bool f1 = B > C;
    bool f2 = C == D;
    bool f3 = B != E;

    return 0;
}