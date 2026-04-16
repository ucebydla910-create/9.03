#include <Windows.h>
#include "Ok.hpp"
#include <string>
#include <iostream>

class Fraction
{
public:
	Fraction() : numerator (0), denominator (1) {}
	Fraction(long double numerator, long double denominator) : numerator(numerator), denominator(denominator) {}

	void SetNumerator(long double numerator)
	{
		this->numerator = numerator;
	}
	void SetDenominator(long double denominator)
	{
		this->denominator = denominator;
	}
	void SetFraction(long double numerator, long double denominator)
	{
		this->numerator = numerator;
		this->denominator = denominator;
	}

	long double GetNumerator()
	{
		return numerator;
	}

	long double GetDenominator()
	{
		return denominator;
	}

	long double GetFraction()
	{
		return numerator / denominator;
	}

	Fraction& Sum(Fraction fraction)
	{
		Fraction newF;
		newF.SetDenominator(this ->denominator * fraction.GetDenominator());
		newF.SetNumerator(this->numerator * fraction.denominator + fraction.numerator * this->denominator);
		return newF;
	}
	Fraction& Subtract(Fraction fraction)
	{
		Fraction newF;
		newF.SetDenominator(this->denominator * fraction.GetDenominator());
		newF.SetNumerator(this->numerator * fraction.denominator - fraction.numerator * this->denominator);
		return newF;
	}
	Fraction& Multiply(Fraction fraction)
	{
		Fraction newF;
		newF.SetDenominator(this->denominator * fraction.GetDenominator());
		newF.SetNumerator(this->numerator * fraction.numerator);
		return newF;
	}
	Fraction& Division(Fraction fraction)
	{
		Fraction newF;
		newF.SetDenominator(this->denominator * fraction.GetDenominator());
		newF.SetNumerator(this->denominator * fraction.denominator);
		return newF;
	}
private:
	long double numerator = 0;
	long double denominator = 1;
};