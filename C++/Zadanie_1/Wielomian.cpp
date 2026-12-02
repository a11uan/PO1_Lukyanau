#include "Wielomian.h"
#include <cmath>
#include <string>

using namespace std;

static bool Zero(double a)
{
    return fabs(a) < 1e-10;
}

static bool Cyfra(char c)
{
    return c >= '0' && c <= '9';
}

static string UsunOdstepy(const char *napis)
{
    string wynik;
    for (int i = 0; napis[i] != '\0'; i++)
        if (napis[i] != ' ' && napis[i] != '\t' && napis[i] != '\n' && napis[i] != '\r')
            wynik += napis[i];
    return wynik;
}

static void AnalizujJednomian(const string &s, int &poz, double &wsp, int &st)
{
    if (poz > 0 && s[poz] != '+' && s[poz] != '-')
        throw Wielomian::BladSkladni();

    int znak = 1;
    if (s[poz] == '-')
    {
        znak = -1;
        poz++;
    }
    else if (s[poz] == '+')
        poz++;

    bool jestLiczba = false;
    wsp = 0;
    while (Cyfra(s[poz]))
    {
        wsp = wsp * 10 + (s[poz] - '0');
        poz++;
        jestLiczba = true;
    }
    if (s[poz] == '.')
    {
        poz++;
        if (!Cyfra(s[poz]))
            throw Wielomian::BladSkladni();
        double waga = 0.1;
        while (Cyfra(s[poz]))
        {
            wsp += (s[poz] - '0') * waga;
            waga /= 10;
            poz++;
        }
        jestLiczba = true;
    }

    if (s[poz] == 'x')
    {
        poz++;
        if (!jestLiczba)
            wsp = 1;
        st = 1;
        if (s[poz] == '^')
        {
            poz++;
            if (!Cyfra(s[poz]))
                throw Wielomian::BladSkladni();
            st = 0;
            while (Cyfra(s[poz]))
            {
                st = st * 10 + (s[poz] - '0');
                poz++;
            }
        }
    }
    else
    {
        if (!jestLiczba)
            throw Wielomian::BladSkladni();
        st = 0;
    }
    wsp *= znak;
}

static int OkreslStopien(const string &s)
{
    int najwiekszy = 0;
    int poz = 0;
    double wsp;
    int st;
    while (poz < (int)s.length())
    {
        AnalizujJednomian(s, poz, wsp, st);
        if (st > najwiekszy)
            najwiekszy = st;
    }
    return najwiekszy;
}

void Wielomian::PrzydzielPamiec(int st)
{
    stopien = st;
    wspolczynnik = new double[st + 1];
    for (int i = 0; i <= st; i++)
        wspolczynnik[i] = 0;
}

void Wielomian::PoprawStopien()
{
    while (stopien > 0 && Zero(wspolczynnik[stopien]))
        stopien--;
}

Wielomian::Wielomian()
{
    PrzydzielPamiec(0);
}

Wielomian::Wielomian(int st, const double *wsp)
{
    PrzydzielPamiec(st);
    for (int i = 0; i <= st; i++)
        wspolczynnik[i] = wsp[i];
    PoprawStopien();
}

Wielomian::Wielomian(const char *napis)
{
    string s = UsunOdstepy(napis);

    PrzydzielPamiec(OkreslStopien(s));

    int poz = 0;
    double wsp;
    int st;
    while (poz < (int)s.length())
    {
        AnalizujJednomian(s, poz, wsp, st);
        wspolczynnik[st] += wsp;
    }
    PoprawStopien();
}

Wielomian::Wielomian(const Wielomian &w)
{
    wspolczynnik = 0;
    *this = w;
}

Wielomian::~Wielomian()
{
    delete[] wspolczynnik;
}

double Wielomian::operator[](int i) const
{
    if (i < 0 || i > stopien)
        return 0;
    return wspolczynnik[i];
}

double Wielomian::operator()(double x) const
{
    double wynik = wspolczynnik[stopien];
    for (int i = stopien - 1; i >= 0; i--)
        wynik = wynik * x + wspolczynnik[i];
    return wynik;
}

void Wielomian::Pokaz(ostream &os) const
{
    bool pierwszy = true;
    for (int i = stopien; i >= 0; i--)
    {
        double a = wspolczynnik[i];
        if (Zero(a))
            continue;

        if (a < 0)
        {
            os << "-";
            a = -a;
        }
        else if (!pierwszy)
            os << "+";

        if (a != 1 || i == 0)
            os << a;
        if (i >= 1)
            os << "x";
        if (i >= 2)
            os << "^" << i;

        pierwszy = false;
    }
    if (pierwszy)
        os << "0";
}

Wielomian Wielomian::Pochodna(int ktora) const
{
    if (ktora > 1)
        return Pochodna().Pochodna(ktora - 1);

    if (stopien == 0)
        return Wielomian();

    double *wsp = new double[stopien];
    for (int i = 1; i <= stopien; i++)
        wsp[i - 1] = i * wspolczynnik[i];
    Wielomian wynik(stopien - 1, wsp);
    delete[] wsp;
    return wynik;
}

Wielomian &Wielomian::operator=(const Wielomian &w)
{
    if (this == &w)
        return *this;

    delete[] wspolczynnik;
    PrzydzielPamiec(w.stopien);
    for (int i = 0; i <= stopien; i++)
        wspolczynnik[i] = w.wspolczynnik[i];
    return *this;
}

Wielomian &Wielomian::operator+=(const Wielomian &w)
{
    if (w.stopien > stopien)
    {
        double *nowa = new double[w.stopien + 1];
        for (int i = 0; i <= w.stopien; i++)
        {
            if (i <= stopien)
                nowa[i] = wspolczynnik[i];
            else
                nowa[i] = 0;
        }
        delete[] wspolczynnik;
        wspolczynnik = nowa;
        stopien = w.stopien;
    }

    for (int i = 0; i <= w.stopien; i++)
        wspolczynnik[i] += w.wspolczynnik[i];

    PoprawStopien();
    return *this;
}

Wielomian &Wielomian::operator-=(const Wielomian &w)
{
    Wielomian minus(w);
    minus *= -1;
    return *this += minus;
}

Wielomian &Wielomian::operator*=(const Wielomian &w)
{
    int st = stopien + w.stopien;
    double *wynik = new double[st + 1];
    for (int i = 0; i <= st; i++)
        wynik[i] = 0;

    for (int i = 0; i <= stopien; i++)
        for (int j = 0; j <= w.stopien; j++)
            wynik[i + j] += wspolczynnik[i] * w.wspolczynnik[j];

    delete[] wspolczynnik;
    wspolczynnik = wynik;
    stopien = st;
    PoprawStopien();
    return *this;
}

void Wielomian::Dziel(const Wielomian &dzielnik, Wielomian &iloraz, Wielomian &reszta) const
{
    if (dzielnik.stopien == 0 && Zero(dzielnik.wspolczynnik[0]))
        throw DzieleniePrzezZero();

    reszta = *this;
    if (stopien < dzielnik.stopien)
    {
        iloraz = Wielomian();
        return;
    }

    int st = stopien - dzielnik.stopien;
    double *q = new double[st + 1];
    for (int i = st; i >= 0; i--)
    {
        q[i] = reszta.wspolczynnik[i + dzielnik.stopien] / dzielnik.wspolczynnik[dzielnik.stopien];
        for (int j = 0; j <= dzielnik.stopien; j++)
            reszta.wspolczynnik[i + j] -= q[i] * dzielnik.wspolczynnik[j];
    }
    reszta.PoprawStopien();

    iloraz = Wielomian(st, q);
    delete[] q;
}

Wielomian &Wielomian::operator/=(const Wielomian &w)
{
    Wielomian iloraz, reszta;
    Dziel(w, iloraz, reszta);
    *this = iloraz;
    return *this;
}

Wielomian &Wielomian::operator%=(const Wielomian &w)
{
    Wielomian iloraz, reszta;
    Dziel(w, iloraz, reszta);
    *this = reszta;
    return *this;
}

Wielomian &Wielomian::operator+=(double c)
{
    wspolczynnik[0] += c;
    return *this;
}

Wielomian &Wielomian::operator-=(double c)
{
    wspolczynnik[0] -= c;
    return *this;
}

Wielomian &Wielomian::operator*=(double c)
{
    for (int i = 0; i <= stopien; i++)
        wspolczynnik[i] *= c;
    PoprawStopien();
    return *this;
}

Wielomian &Wielomian::operator/=(double c)
{
    if (Zero(c))
        throw DzieleniePrzezZero();
    for (int i = 0; i <= stopien; i++)
        wspolczynnik[i] /= c;
    return *this;
}

Wielomian &Wielomian::operator%=(double c)
{
    if (Zero(c))
        throw DzieleniePrzezZero();
    *this = Wielomian();
    return *this;
}

Wielomian operator+(const Wielomian &a, const Wielomian &b)
{
    Wielomian wynik(a);
    wynik += b;
    return wynik;
}

Wielomian operator+(const Wielomian &a, double c)
{
    Wielomian wynik(a);
    wynik += c;
    return wynik;
}

Wielomian operator+(double c, const Wielomian &a)
{
    return a + c;
}

Wielomian operator-(const Wielomian &a, const Wielomian &b)
{
    Wielomian wynik(a);
    wynik -= b;
    return wynik;
}

Wielomian operator-(const Wielomian &a, double c)
{
    Wielomian wynik(a);
    wynik -= c;
    return wynik;
}

Wielomian operator-(double c, const Wielomian &a)
{
    Wielomian wynik(a);
    wynik *= -1;
    wynik += c;
    return wynik;
}

Wielomian operator*(const Wielomian &a, const Wielomian &b)
{
    Wielomian wynik(a);
    wynik *= b;
    return wynik;
}

Wielomian operator*(const Wielomian &a, double c)
{
    Wielomian wynik(a);
    wynik *= c;
    return wynik;
}

Wielomian operator*(double c, const Wielomian &a)
{
    return a * c;
}

Wielomian operator/(const Wielomian &a, const Wielomian &b)
{
    Wielomian wynik(a);
    wynik /= b;
    return wynik;
}

Wielomian operator/(const Wielomian &a, double c)
{
    Wielomian wynik(a);
    wynik /= c;
    return wynik;
}

Wielomian operator/(double c, const Wielomian &a)
{
    Wielomian wynik(0, &c);
    wynik /= a;
    return wynik;
}

Wielomian operator%(const Wielomian &a, const Wielomian &b)
{
    Wielomian wynik(a);
    wynik %= b;
    return wynik;
}

Wielomian operator%(const Wielomian &a, double c)
{
    Wielomian wynik(a);
    wynik %= c;
    return wynik;
}

Wielomian operator%(double c, const Wielomian &a)
{
    Wielomian wynik(0, &c);
    wynik %= a;
    return wynik;
}

ostream &operator<<(ostream &os, const Wielomian &w)
{
    w.Pokaz(os);
    return os;
}

istream &operator>>(istream &is, Wielomian &w)
{
    string napis;
    is >> ws;
    if (getline(is, napis))
        w = Wielomian(napis.c_str());
    return is;
}
