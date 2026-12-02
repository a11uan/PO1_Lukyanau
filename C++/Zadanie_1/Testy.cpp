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

    cout << "\n konstruktory " << endl;
    double tab[] = {2, 5, 16, 0, 12, 4};
    int n = sizeof(tab) / sizeof(*tab);

    Wielomian a;
    Wielomian b(n - 1, tab);
    Wielomian c("2x^3-3.5x+2.3");
    Wielomian d(b);
    Wielomian e(" - x ^ 2 + 4 x - 7 ");
    Wielomian f("x^2+3x^2-x^2+1");

    cout << "bezargumentowy: " << a << "   (ma byc: 0)" << endl;
    cout << "z tablicy: " << b << "   (ma byc: 4x^5+12x^4+16x^2+5x+2)" << endl;
    cout << "z napisu: " << c << "   (ma byc: 2x^3-3.5x+2.3)" << endl;
    cout << "kopiujacy: " << d << "   (ma byc: 4x^5+12x^4+16x^2+5x+2)" << endl;
    cout << "ze spacjami: " << e << "   (ma byc: -x^2+4x-7)" << endl;
    cout << "kilka razy ta sama potega: " << f << "   (ma byc: 3x^2+1)" << endl;

    d += 100;
    cout << "po zmianie kopii, oryginal: " << b << "   (ma byc: 4x^5+12x^4+16x^2+5x+2)" << endl;


    cout << "\n wielomian i wielomian " << endl;
    cout << "w1 + w2 = " << w1 + w2 << "   (ma byc: -x^3-3x^2+3x-14)" << endl;
    cout << "w1 - w2 = " << w1 - w2 << "   (ma byc: x^3-3x^2+x)" << endl;
    cout << "w1 * w2 = " << w1 * w2 << "   (ma byc: 3x^5-2x^4+4x^3+23x^2-21x+49)" << endl;
    cout << "w2 / w1 = " << w2 / w1 << "   (ma byc: 0.333333x+0.222222)" << endl;
    cout << "w2 % w1 = " << w2 % w1 << "   (ma byc: 2.88889x-5.44444)" << endl;

    Wielomian p("x^3+2x^2-5x+1");
    Wielomian q("x-2");
    cout << "(x^3+2x^2-5x+1) / (x-2) = " << p / q << "   (ma byc: x^2+4x+3)" << endl;
    cout << "(x^3+2x^2-5x+1) % (x-2) = " << p % q << "   (ma byc: 7)" << endl;
    cout << "sprawdzenie (p/q)*q + p%q = " << (p / q) * q + p % q << "   (ma byc: x^3+2x^2-5x+1)" << endl;


    cout << "\n wielomian i liczba, liczba i wielomian " << endl;
    cout << "w1 + 5 = " << w1 + 5 << "   (ma byc: -3x^2+2x-2)" << endl;
    cout << "5 + w1 = " << 5 + w1 << "   (ma byc: -3x^2+2x-2)" << endl;
    cout << "w1 - 3 = " << w1 - 3 << "   (ma byc: -3x^2+2x-10)" << endl;
    cout << "10 - w1 = " << 10 - w1 << "   (ma byc: 3x^2-2x+17)" << endl;
    cout << "w1 * 2 = " << w1 * 2 << "   (ma byc: -6x^2+4x-14)" << endl;
    cout << "2 * w1 = " << 2 * w1 << "   (ma byc: -6x^2+4x-14)" << endl;
    cout << "w1 / 2 = " << w1 / 2 << "   (ma byc: -1.5x^2+x-3.5)" << endl;
    cout << "w1 % 2 = " << w1 % 2 << "   (ma byc: 0)" << endl;
    cout << "4 / (2x+1) = " << 4 / Wielomian("2x+1") << "   (ma byc: 0)" << endl;
    cout << "4 % (2x+1) = " << 4 % Wielomian("2x+1") << "   (ma byc: 4)" << endl;


    cout << "\n operatory z przypisaniem " << endl;
    Wielomian r("x+1");
    r += r;
    cout << "r += r: " << r << "   (ma byc: 2x+2)" << endl;
    r *= r;
    cout << "r *= r: " << r << "   (ma byc: 4x^2+8x+4)" << endl;
    r /= 4;
    cout << "r /= 4: " << r << "   (ma byc: x^2+2x+1)" << endl;
    r %= Wielomian("x+1");
    cout << "r %= (x+1): " << r << "   (ma byc: 0)" << endl;
    Wielomian s("x^2-1");
    s -= s;
    cout << "s -= s: " << s << "   (ma byc: 0)" << endl;


    cout << "\n [] () Stopien() Pochodna() " << endl;
    cout << "w1.Stopien() = " << w1.Stopien() << "   (ma byc: 2)" << endl;
    cout << "w1[0] = " << w1[0] << ", w1[2] = " << w1[2] << ", w1[7] = " << w1[7] << "   (ma byc: -7, -3, 0)" << endl;
    cout << "w1(5) = " << w1(5) << "   (ma byc: -72)" << endl;
    cout << "w2(2) = " << w2(2) << "   (ma byc: -13)" << endl;
    cout << "c' = " << c.Pochodna() << "   (ma byc: 6x^2-3.5)" << endl;
    cout << "c'' = " << c.Pochodna(2) << "   (ma byc: 12x)" << endl;
    cout << "c'''' = " << c.Pochodna(4) << "   (ma byc: 0)" << endl;


    cout << "\n wyjatki " << endl;
    try
    {
        Wielomian zly("2x+abc");
        cout << "nie bylo wyjatku :(" << endl;
    }
    catch (Wielomian::BladSkladni)
    {
        cout << "\"2x+abc\" -> BladSkladni, ok" << endl;
    }

    try
    {
        Wielomian zly("2x3");
        cout << "nie bylo wyjatku :(" << endl;
    }
    catch (Wielomian::BladSkladni)
    {
        cout << "\"2x3\" -> BladSkladni, ok" << endl;
    }

    try
    {
        cout << w1 / Wielomian() << endl;
        cout << "nie bylo wyjatku :(" << endl;
    }
    catch (Wielomian::DzieleniePrzezZero)
    {
        cout << "w1 / 0 -> DzieleniePrzezZero, ok" << endl;
    }

    cout << "\n wczytywanie " << endl;
    try
    {
        Wielomian x, y;
        double punkt;

        cout << "Podaj wielomian a (np. 3x^5-2x^2+7): ";
        cin >> x;
        cout << "Podaj wielomian b: ";
        cin >> y;
        cout << "Podaj punkt x: ";
        cin >> punkt;

        cout << "a + b = " << x + y << endl;
        cout << "a - b = " << x - y << endl;
        cout << "a * b = " << x * y << endl;
        cout << "a(x) = " << x(punkt) << ", b(x) = " << y(punkt) << endl;
        cout << "a' = " << x.Pochodna() << endl;
        cout << "a / b = " << x / y << ", reszta: " << x % y << endl;
    }
    catch (Wielomian::BladSkladni)
    {
        cout << "Niepoprawny zapis wielomianu." << endl;
    }
    catch (Wielomian::DzieleniePrzezZero)
    {
        cout << "Nie mozna dzielic przez 0." << endl;
    }

    return 0;
}
