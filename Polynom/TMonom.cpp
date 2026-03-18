#include "TMonom.h"
#include <stdexcept>

TMonom::TMonom()
{
    dim = 0;
    a = 0;
    left = nullptr;
    right = nullptr;
}

TMonom::TMonom(int dim_) : TMonom()
{
    if (dim_ <= 0) throw std::invalid_argument("Dimension must be positive");
    dim = dim_;
    t.resize(dim, 0.0);
}

TMonom::TMonom(std::initializer_list<double> _t, double _a) : TMonom()
{
    dim = _t.size();
    t = _t;
    a = _a;
}

TMonom::TMonom(const TMonom& m) : TMonom(m.dim)
{
    t = m.t;
    a = m.a;
    left = nullptr;
    right = nullptr;
}

TMonom TMonom::operator+(const TMonom& m)
{
    if (*this != m) throw std::invalid_argument("Monomials have different degrees");
    TMonom add(*this);
    add.a += m.a;
    return add;
}

TMonom TMonom::operator-(const TMonom& m)
{
    if (*this != m) throw std::invalid_argument("Monomials have different degrees");
    TMonom sub(*this);
    sub.a -= m.a;
    return sub;
}

TMonom TMonom::operator*(const TMonom& m)
{
    if (dim != m.dim) throw std::invalid_argument("Dimensions don't match");
    TMonom mul(*this);
    mul.a *= m.a;
    for (int i = 0; i < dim; i++)
    {
        mul.t[i] += m.t[i];
    }
    return mul;
}

TMonom& TMonom::operator=(const TMonom& m)
{
    if (this == &m) return *this;
    a = m.a;
    t = m.t;
    dim = m.dim;
    left = nullptr;
    right = nullptr;
    return *this;
}

bool TMonom::operator>(const TMonom& m) const
{
    if (dim != m.dim) throw std::invalid_argument("Dimensions don't match");
    for (int i = 0; i < dim; i++)
    {
        if (t[i] > m.t[i]) return true;
        if (t[i] < m.t[i]) return false;
    }
    return false;
}

bool TMonom::operator<(const TMonom& m) const
{
    if (dim != m.dim) throw std::invalid_argument("Dimensions don't match");
    for (int i = 0; i < dim; i++)
    {
        if (t[i] < m.t[i]) return true;
        if (t[i] > m.t[i]) return false;
    }
    return false;
}

bool TMonom::operator==(const TMonom& m) const
{
    if (dim != m.dim) return false;
    for (int i = 0; i < dim; i++)
    {
        if (t[i] != m.t[i]) return false;
    }
    return true;
}

bool TMonom::operator!=(const TMonom& m) const
{
    return !(*this == m);
}

int TMonom::GetDim() const
{
    return dim;
}

double TMonom::GetA() const
{
    return a;
}

std::vector<double> TMonom::GetT() const
{
    return t;
}

TMonom* TMonom::GetLeft() const
{
    return left;
}

TMonom* TMonom::GetRight() const
{
    return right;
}

void TMonom::SetA(double _a)
{
    a = _a;
}

void TMonom::SetT(std::vector<double> _t)
{
    t = _t;
    dim = _t.size();
}

void TMonom::SetLeft(TMonom* _m)
{
    left = _m;
}

void TMonom::SetRight(TMonom* _m)
{
    right = _m;
}