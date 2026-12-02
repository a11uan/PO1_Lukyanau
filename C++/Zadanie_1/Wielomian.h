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
    void Dziel(const Wielomian &dzielnik, Wielomian &iloraz, Wielomian &reszta) const;

public:
    class BladSkladni {};
    class DzieleniePrzezZero {};

    Wielomian();
    Wielomian(int st, const double *wsp);
    Wielomian(const char *napis);
    Wielomian(const Wielomian &w);
    ~Wielomian();

    int Stopien() const { return stopien; }
    double operator[](int i) const;
    double operator()(double x) const;

    void Pokaz(std::ostream &os = std::cout) const;
    Wielomian Pochodna(int ktora = 1) const;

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

std::ostream &operator<<(std::ostream &os, const Wielomian &w);
std::istream &operator>>(std::istream &is, Wielomian &w);

#endif
