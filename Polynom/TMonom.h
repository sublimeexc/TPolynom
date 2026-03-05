#pragma once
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
	TMonom& operator=(const TMonom& m);
	bool operator>(const TMonom& m);
	bool operator<(const TMonom& m);
	bool operator==(const TMonom& m);
	bool operator!=(const TMonom& m);

	int GetDim();
	double GetA() const;
	std::vector<double> GetT();

	TMonom* GetLeft();
	TMonom* GetRight();

	void SetA(double a);
	void SetT(std::vector<double> t);
	void SetLeft(TMonom* m);
	void SetRight(TMonom* m);

	friend TPolynom;
};