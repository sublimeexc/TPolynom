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
    TPolynom(TPolynom&& p) noexcept;
    ~TPolynom();

    TPolynom operator+(const TPolynom& p) const;
    TPolynom operator-(const TPolynom& p) const;
    TPolynom operator*(const TPolynom& p) const;
    TPolynom& operator=(const TPolynom& p);
    TPolynom& operator=(TPolynom&& p) noexcept;
    TPolynom& operator+=(const TPolynom& p);
    TPolynom& operator-=(const TPolynom& p);
    TPolynom& operator*=(const TPolynom& p);
    TPolynom& operator+=(const TMonom& m);
    TPolynom& operator-=(const TMonom& m);
    TPolynom& operator*=(const TMonom& m);
    TPolynom Derivative(int respect);
    TPolynom Integral(int respect);

    bool operator>(const TPolynom& p) const;
    bool operator<(const TPolynom& p) const;
    bool operator==(const TPolynom& p) const;
    bool operator!=(const TPolynom& p) const;

    TPolynomIterator begin();
    TPolynomIterator end();
    const TPolynomIterator begin() const;
    const TPolynomIterator end() const;

    TMonom* operator[](int i);
    size_t GetSize() const { return size; }
    int GetDim() const { return dim; }
    bool IsEmpty() const { return size == 0; }

    friend std::istream& operator>>(std::istream& istr, TPolynom& p);
    friend std::ostream& operator<<(std::ostream& ostr, const TPolynom& p);
private:
    void InsertMonom(const TMonom& m);
};



class TPolynomIterator
{
protected:
    TPolynom* p;
    TMonom* m;
public:
    TPolynomIterator(TPolynom& polynom, TMonom* monom) : p(&polynom), m(monom) {}
    TPolynomIterator(const TPolynom& polynom, TMonom* monom) : p(const_cast<TPolynom*>(&polynom)), m(monom) {}

    TPolynomIterator& operator++()
    {
        if (m != nullptr) m = m->GetRight();
        return *this;
    }

    TPolynomIterator operator++(int)
    {
        TPolynomIterator tmp = *this;
        if (m != nullptr) m = m->GetRight();
        return tmp;
    }

    bool operator!=(const TPolynomIterator& pi) const
    {
        return m != pi.m;
    }

    bool operator==(const TPolynomIterator& pi) const
    {
        return m == pi.m;
    }

    TMonom& operator*() const
    {
        return *m;
    }

    TMonom* operator->() const
    {
        return m;
    }
};