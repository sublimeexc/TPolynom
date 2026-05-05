#pragma once
#include <iostream>
#include <vector>
class TPolynom;

class TMonom
{
protected:
    int dim;
    double a;
    std::vector<double> t;
    TMonom* left;
    TMonom* right;
public:
    TMonom();
    TMonom(int dim_);
    TMonom(std::initializer_list<double> _t, double _a = 1.0);
    TMonom(const TMonom& m);

    TMonom operator+(const TMonom& m);
    TMonom operator-(const TMonom& m);
    TMonom operator*(const TMonom& m);
    TMonom Derivative(int respect);
    TMonom Integral(int respect);
    TMonom& operator=(const TMonom& m);
    bool operator>(const TMonom& m) const;
    bool operator<(const TMonom& m) const;
    bool operator==(const TMonom& m) const;
    bool operator!=(const TMonom& m) const;

    int GetDim() const;
    double GetA() const;
    std::vector<double> GetT() const;

    TMonom* GetLeft() const;
    TMonom* GetRight() const;

    void SetA(double a);
    void SetT(std::vector<double> t);
    void SetLeft(TMonom* m);
    void SetRight(TMonom* m);

    friend std::istream& operator>>(std::istream& istr, TMonom& p);
    friend std::ostream& operator<<(std::ostream& ostr, const TMonom& m);
    friend TPolynom;
};