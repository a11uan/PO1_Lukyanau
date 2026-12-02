#ifndef WIELOMIAN_H
#define WIELOMIAN_H

#include <iostream>

class Wielomian
{
private:
    int stopien;
    double *wspolczynnik;

    void PrzydzielPamiec(int st);
    void PoprawStopien();
    void Dziel(const Wielomian &dzielnik, Wielomian &iloraz, Wielomian &reszta);

public:
    Wielomian();
    Wielomian(int st, const double *wsp);
    Wielomian(const char *napis);
    Wielomian(const Wielomian &w);
    ~Wielomian();

    int Stopien() { return stopien; }
    double operator[](int i);
    double operator()(double x);

    void Pokaz();
    Wielomian Pochodna(int ktora = 1);

    Wielomian &operator=(const Wielomian &w);

    Wielomian &operator+=(const Wielomian &w);
    Wielomian &operator-=(const Wielomian &w);
    Wielomian &operator*=(const Wielomian &w);
    Wielomian &operator/=(const Wielomian &w);
    Wielomian &operator%=(const Wielomian &w);

    Wielomian &operator+=(double c);
    Wielomian &operator-=(double c);
    Wielomian &operator*=(double c);
    Wielomian &operator/=(double c);
    Wielomian &operator%=(double c);

    friend std::ostream &operator<<(std::ostream &os, const Wielomian &w);
};

Wielomian operator+(const Wielomian &a, const Wielomian &b);
Wielomian operator+(const Wielomian &a, double c);
Wielomian operator+(double c, const Wielomian &a);

Wielomian operator-(const Wielomian &a, const Wielomian &b);
Wielomian operator-(const Wielomian &a, double c);
Wielomian operator-(double c, const Wielomian &a);

Wielomian operator*(const Wielomian &a, const Wielomian &b);
Wielomian operator*(const Wielomian &a, double c);
Wielomian operator*(double c, const Wielomian &a);

Wielomian operator/(const Wielomian &a, const Wielomian &b);
Wielomian operator/(const Wielomian &a, double c);
Wielomian operator/(double c, const Wielomian &a);

Wielomian operator%(const Wielomian &a, const Wielomian &b);
Wielomian operator%(const Wielomian &a, double c);
Wielomian operator%(double c, const Wielomian &a);

std::istream &operator>>(std::istream &is, Wielomian &w);

#endif
