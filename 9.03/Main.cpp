#include <Windows.h>
#include "Ok.hpp"
#include <string>
#include <iostream>
#include <cmath>   // для std::fabs

class Fraction
{
public:
    // Конструкторы
    Fraction() : numerator(0), denominator(1) {}
    Fraction(long double numerator, long double denominator)
        : numerator(numerator), denominator(denominator)
    {
        if (denominator == 0) denominator = 1; // защита от нуля
    }
    // Конструктор от double (для неявного преобразования)
    Fraction(long double value) : numerator(value), denominator(1) {}

    // Копирующий конструктор
    Fraction(const Fraction& other)
        : numerator(other.numerator), denominator(other.denominator)
    {
    }

    // Оператор присваивания (копирование)
    Fraction& operator=(const Fraction& other)
    {
        if (this != &other) {
            numerator = other.numerator;
            denominator = other.denominator;
        }
        return *this;
    }
    void SetNumerator(long double numerator) { this->numerator = numerator; }
    void SetDenominator(long double denominator)
    {
        if (denominator != 0) this->denominator = denominator;
    }
    void SetFraction(long double numerator, long double denominator)
    {
        this->numerator = numerator;
        if (denominator != 0) this->denominator = denominator;
    }

    long double GetNumerator() const { return numerator; }
    long double GetDenominator() const { return denominator; }
    long double GetFraction() const { return numerator / denominator; }

    // Арифметические методы (исправлены – возвращают объект, не ссылку)
    Fraction Sum(const Fraction& fraction) const
    {
        long double newDenom = denominator * fraction.denominator;
        long double newNum = numerator * fraction.denominator + fraction.numerator * denominator;
        return Fraction(newNum, newDenom);
    }

    Fraction Subtract(const Fraction& fraction) const
    {
        long double newDenom = denominator * fraction.denominator;
        long double newNum = numerator * fraction.denominator - fraction.numerator * denominator;
        return Fraction(newNum, newDenom);
    }

    Fraction Multiply(const Fraction& fraction) const
    {
        return Fraction(numerator * fraction.numerator, denominator * fraction.denominator);
    }

    Fraction Division(const Fraction& fraction) const
    {
        return Fraction(numerator * fraction.denominator, denominator * fraction.numerator);
    }

    double ToDouble() const { return static_cast<double>(numerator / denominator); }

    // Унарный минус
    Fraction operator-() const { return Fraction(-numerator, denominator); }

    // Составные операторы присваивания (члены класса)
    Fraction& operator+=(const Fraction& other)
    {
        *this = *this + other;
        return *this;
    }
    Fraction& operator-=(const Fraction& other)
    {
        *this = *this - other;
        return *this;
    }
    Fraction& operator*=(const Fraction& other)
    {
        *this = *this * other;
        return *this;
    }
    Fraction& operator/=(const Fraction& other)
    {
        *this = *this / other;
        return *this;
    }

private:
    long double numerator;
    long double denominator;
};

// Бинарные арифметические операторы (не члены класса) 
Fraction operator+(const Fraction& a, const Fraction& b)
{
    return a.Sum(b);
}

Fraction operator-(const Fraction& a, const Fraction& b)
{
    return a.Subtract(b);
}

Fraction operator*(const Fraction& a, const Fraction& b)
{
    return a.Multiply(b);
}

Fraction operator/(const Fraction& a, const Fraction& b)
{
    return a.Division(b);
}

// Операторы сравнения (используют значение дроби как double)
bool operator==(const Fraction& a, const Fraction& b)
{
    // Сравниваем перекрёстным умножением, чтобы избежать погрешностей double
    return a.GetNumerator() * b.GetDenominator() == b.GetNumerator() * a.GetDenominator();
}

bool operator!=(const Fraction& a, const Fraction& b)
{
    return !(a == b);
}

bool operator<(const Fraction& a, const Fraction& b)
{
    return a.GetNumerator() * b.GetDenominator() < b.GetNumerator() * a.GetDenominator();
}

bool operator>(const Fraction& a, const Fraction& b)
{
    return b < a;
}

bool operator<=(const Fraction& a, const Fraction& b)
{
    return !(b < a);
}

bool operator>=(const Fraction& a, const Fraction& b)
{
    return !(a < b);
}
