#include "Poly.h"
#include <cmath>

using namespace std;

static const double EPSILON = 1e-12;

static bool isZero(double d)
{
	return fabs(d) < EPSILON;
}

Poly::CoefRef::CoefRef(Poly& p, unsigned int exp) : poly(p), exp(exp) {}

Poly::CoefRef::operator double() const
{
	return poly.getCoef(exp);
}

Poly::CoefRef& Poly::CoefRef::operator=(double c)
{
	poly.setCoef(exp, c);
	return *this;
}

Poly::CoefRef& Poly::CoefRef::operator=(const CoefRef& other)
{
	return *this = static_cast<double>(other);
}

Poly::Poly() {}

Poly::Poly(double d)
{
	setCoef(0, d);
}

double Poly::getCoef(unsigned int exp) const
{
	map<unsigned int, double>::const_iterator it = terms.find(exp);
	return it != terms.end() ? it->second : 0.0;
}

void Poly::setCoef(unsigned int exp, double c)
{
	if (isZero(c))
		terms.erase(exp);
	else
		terms[exp] = c;
}

Poly::CoefRef Poly::operator[](unsigned int exp)
{
	return CoefRef(*this, exp);
}

double Poly::operator[](unsigned int exp) const
{
	return getCoef(exp);
}

double Poly::operator()(double x) const
{
	double res = 0.0;
	for (map<unsigned int, double>::const_iterator it = terms.begin();
		 it != terms.end(); ++it)
		res += it->second * pow(x, it->first);
	return res;
}

Poly& Poly::operator+=(const Poly& other)
{
	for (map<unsigned int, double>::const_iterator it = other.terms.begin();
		 it != other.terms.end(); ++it)
		setCoef(it->first, getCoef(it->first) + it->second);
	return *this;
}

Poly& Poly::operator-=(const Poly& other)
{
	for (map<unsigned int, double>::const_iterator it = other.terms.begin();
		 it != other.terms.end(); ++it)
		setCoef(it->first, getCoef(it->first) - it->second);
	return *this;
}

Poly& Poly::operator*=(const Poly& other)
{
	map<unsigned int, double> res;
	for (map<unsigned int, double>::const_iterator i = terms.begin();
		 i != terms.end(); ++i)
		for (map<unsigned int, double>::const_iterator j = other.terms.begin();
			 j != other.terms.end(); ++j)
			res[i->first + j->first] += i->second * j->second;

	terms.clear();
	for (map<unsigned int, double>::const_iterator it = res.begin();
		 it != res.end(); ++it)
		setCoef(it->first, it->second);
	return *this;
}

ostream& operator<<(ostream& os, const Poly& p)
{
	if (p.terms.empty())
		return os << 0;

	for (map<unsigned int, double>::const_reverse_iterator it =
			 p.terms.rbegin();
		 it != p.terms.rend(); ++it) {
		unsigned int exp = it->first;
		double c = it->second;

		if (it == p.terms.rbegin())
			os << (c < 0.0 ? "-" : "");
		else
			os << (c < 0.0 ? " - " : " + ");

		double a = fabs(c);
		if (a != 1.0 || exp == 0)
			os << a;
		if (exp >= 1)
			os << "x";
		if (exp >= 2)
			os << "^" << exp;
	}
	return os;
}

Poly operator+(const Poly& p1, const Poly& p2)
{
	Poly res = p1;
	return res += p2;
}

Poly operator-(const Poly& p1, const Poly& p2)
{
	Poly res = p1;
	return res -= p2;
}

Poly operator*(const Poly& p1, const Poly& p2)
{
	Poly res = p1;
	return res *= p2;
}