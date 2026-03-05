#pragma once
#include "TMonom.h"

class TPolynomIterator;

class TPolynom
{
protected:
	int dim;
	size_t size;
	TMonom* root;
public:
	TPolynom();
	TPolynom(int dim_);
	TPolynom(const TPolynom& p);
	TPolynom(TPolynom&& p);
	~TPolynom();

	TPolynom operator+(const TPolynom& p);
	TPolynom operator-(const TPolynom& p);
	TPolynom operator*(const TPolynom& p);
	TPolynom& operator=(const TPolynom& p);
	TPolynom operator+=(const TPolynom& p);
	TPolynom operator-=(const TPolynom& p);
	TPolynom operator*=(const TPolynom& p);
	TPolynom operator+=(const TMonom& p);
	TPolynom operator-=(const TMonom& p);
	TPolynom operator*=(const TMonom& p);
	bool operator>(const TPolynom& p);
	bool operator<(const TPolynom& p);
	bool operator==(const TPolynom& p);
	bool operator!=(const TPolynom& p);

	TPolynomIterator begin() const;
	TPolynomIterator end() const;

	TMonom* operator[](int i);
};

class TPolynomIterator
{
protected:
	TPolynom& p; 
	TMonom* m;
public:
	TPolynomIterator(TPolynom& p, TMonom* m);
	~TPolynomIterator();
	TPolynomIterator operator++()
	{
		if (m != nullptr) m = m->GetRight();
		return *this;
	}
	bool operator!=(const TPolynomIterator& pi)
	{
		if (p != pi.p) return true;
		if (*m != *(pi.m)) return true;
	}
	TMonom* operator*()
	{
		return m;
	}
	TMonom* operator->()
	{
		return m;
	}
};