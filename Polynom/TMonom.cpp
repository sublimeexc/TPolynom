#include "TMonom.h"
#include <iostream>

TMonom::TMonom()
{
    dim = 0;
    a = 0;
    left = nullptr;
    right = nullptr;
}

TMonom::TMonom(int dim_) : TMonom()
{
    if (dim_ <= 0) throw -1;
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
    if (*this != m) throw -1;
    TMonom add(*this);
    add.a += m.a;
    return add;
}

TMonom TMonom::operator-(const TMonom& m)
{
    if (*this != m) throw -1;
    TMonom sub(*this);
    sub.a -= m.a;
    return sub;
}

TMonom TMonom::operator*(const TMonom& m)
{
    if (dim != m.dim) throw -1;
    TMonom mul(*this);
    mul.a *= m.a;
    for (int i = 0; i < dim; i++)
    {
        mul.t[i] += m.t[i];
    }
    return mul;
}

TMonom TMonom::Derivative(int respect)
{
    if (respect >= dim || respect < 0) throw - 1;
    TMonom der(*this);
    der.a *= der.t[respect];
    der.t[respect] -= 1;
    if (der.a == 0) 
        der.t[respect] = 0;
    return der;
}

TMonom TMonom::Integral(int respect)
{
    if (respect >= dim || respect < 0) throw - 1;
    TMonom integr(*this);
    integr.t[respect] += 1;
    integr.a /= integr.t[respect];
    return integr;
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
    if (dim != m.dim) throw -1;
    for (int i = 0; i < dim; i++)
    {
        if (t[i] > m.t[i]) return true;
        if (t[i] < m.t[i]) return false;
    }
    return false;
}

bool TMonom::operator<(const TMonom& m) const
{
    if (dim != m.dim) throw -1;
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

std::istream& operator>>(std::istream& istr, TMonom& p)
{
    int dim_;
    std::cout << "Dimension: ";
    istr >> dim_;
    p.dim = dim_;
    double A;
    std::cout << "Coefficient: ";
    istr >> A;
    p.SetA(A);
    std::vector<double> T;
    std::cout << "Power of variables: ";
    for (int i = 0; i < dim_; i++)
    {
        double j;
        istr >> j;
        T.push_back(j);
    }
    p.SetT(T);
    return istr;
}

std::ostream& operator<<(std::ostream& ostr, const TMonom& m)
{
    ostr << m.GetA() << "*[";
    for (size_t i = 0; i < m.GetT().size(); i++) {
        ostr << m.GetT()[i];
        if (i < m.GetT().size() - 1) 
            ostr << ", ";
    }
    ostr << "]";
    return ostr;
}
