#ifndef POLY_H
#define POLY_H

#include <map>
#include <ostream>

class Poly {
  public:
	class CoefRef {
	  public:
		operator double() const;
		CoefRef& operator=(double c);
		CoefRef& operator=(const CoefRef& other);

	  private:
		friend class Poly;
		CoefRef(Poly& p, unsigned int exp);

		Poly& poly;
		unsigned int exp;
	};

	Poly() = default;
	Poly(double d);

	CoefRef operator[](unsigned int exp);
	double operator[](unsigned int exp) const;
	double operator()(double x) const;

	Poly& operator+=(const Poly& other);
	Poly& operator-=(const Poly& other);
	Poly& operator*=(const Poly& other);

	friend std::ostream& operator<<(std::ostream& os, const Poly& p);

  private:
	double getCoef(unsigned int exp) const;
	void setCoef(unsigned int exp, double c);

	std::map<unsigned int, double> terms;
};

Poly operator+(const Poly& p1, const Poly& p2);
Poly operator-(const Poly& p1, const Poly& p2);
Poly operator*(const Poly& p1, const Poly& p2);

#endif
