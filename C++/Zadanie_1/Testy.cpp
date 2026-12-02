#include <iostream>
#include "Wielomian.h"

using namespace std;

int main()
{
    Wielomian w1("-3x^2+2x-7");
    Wielomian w2("-x^3+x-7");

    cout << "w1 = ";
    w1.Pokaz();
    cout << endl;
    cout << "w2 = " << w2 << endl;

    double tab[] = {2, 5, 16, 0, 12, 4};
    int n = sizeof(tab) / sizeof(*tab);

    Wielomian a;
    Wielomian b(n - 1, tab);
    Wielomian c("2x^3-3.5x+2.3");
    Wielomian d(b);
    Wielomian e(" - x ^ 2 + 4 x - 7 ");
    Wielomian f("x^2+3x^2-x^2+1");

    cout << "a = " << a << endl;
    cout << "b = " << b << endl;
    cout << "c = " << c << endl;
    cout << "d = " << d << endl;
    cout << "e = " << e << endl;
    cout << "f = " << f << endl;

    d += 100;
    cout << "d = " << d << endl;
    cout << "b = " << b << endl;

    cout << "w1 + w2 = " << w1 + w2 << endl;
    cout << "w1 - w2 = " << w1 - w2 << endl;
    cout << "w1 * w2 = " << w1 * w2 << endl;
    cout << "w2 / w1 = " << w2 / w1 << endl;
    cout << "w2 % w1 = " << w2 % w1 << endl;

    Wielomian p("x^3+2x^2-5x+1");
    Wielomian q("x-2");
    cout << "p / q = " << p / q << endl;
    cout << "p % q = " << p % q << endl;

    cout << "w1 + 5 = " << w1 + 5 << endl;
    cout << "5 + w1 = " << 5 + w1 << endl;
    cout << "w1 - 3 = " << w1 - 3 << endl;
    cout << "10 - w1 = " << 10 - w1 << endl;
    cout << "w1 * 2 = " << w1 * 2 << endl;
    cout << "2 * w1 = " << 2 * w1 << endl;
    cout << "w1 / 2 = " << w1 / 2 << endl;
    cout << "w1 % 2 = " << w1 % 2 << endl;
    cout << "4 / q = " << 4 / q << endl;
    cout << "4 % q = " << 4 % q << endl;

    Wielomian r("x+1");
    r += r;
    cout << "r = " << r << endl;
    r *= r;
    cout << "r = " << r << endl;
    r /= 4;
    cout << "r = " << r << endl;
    r %= Wielomian("x+1");
    cout << "r = " << r << endl;
    Wielomian s("x^2-1");
    s -= Wielomian("x^2");
    cout << "s = " << s << endl;

    cout << "w1.Stopien() = " << w1.Stopien() << endl;
    cout << "w1[0] = " << w1[0] << endl;
    cout << "w1[2] = " << w1[2] << endl;
    cout << "w1[7] = " << w1[7] << endl;
    cout << "w1(5) = " << w1(5) << endl;
    cout << "w2(2) = " << w2(2) << endl;
    cout << "c' = " << c.Pochodna() << endl;
    cout << "c'' = " << c.Pochodna(2) << endl;
    cout << "c'''' = " << c.Pochodna(4) << endl;

    Wielomian x, y;
    double punkt;

    cout << "a: ";
    cin >> x;
    cout << "b: ";
    cin >> y;
    cout << "x: ";
    cin >> punkt;

    cout << "a + b = " << x + y << endl;
    cout << "a - b = " << x - y << endl;
    cout << "a * b = " << x * y << endl;
    cout << "a(x) = " << x(punkt) << endl;
    cout << "b(x) = " << y(punkt) << endl;
    cout << "a' = " << x.Pochodna() << endl;
    cout << "a / b = " << x / y << endl;
    cout << "a % b = " << x % y << endl;

    return 0;
}
