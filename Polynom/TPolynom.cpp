#include "TPolynom.h"

TPolynom::TPolynom()
{
	dim = 0;
	size = 0;
	root = nullptr;
}

TPolynom::TPolynom(int dim_) : TPolynom::TPolynom()
{
	dim = dim_;
}

TPolynom::TPolynom(const TPolynom& p) : TPolynom::TPolynom(p.dim)
{
	if (p.size > 0)
	{
		root = new TMonom(*(p.root));
		auto i1 = begin();
		auto i2 = p.begin();
		while (i1 != end() && i2 != p.end())
		{
			if (i2->GetRight() != nullptr)
			{
				(*i1)->SetRight(new TMonom(*((*i2)->GetRight())));
				i1->GetRight()->SetLeft(*i1);
			}
			++i1;
			++i2;
		}
	}
}

TPolynom::TPolynom(TPolynom&& p)
{
	root = p.root;
	dim = p.dim;
	size = p.size;
}
TPolynom::~TPolynom()
{
	TMonom* m = root;
	while (root != nullptr)
	{
		m = root->GetRight();
		delete root;
		root = m;
	}
	size = 0;
	dim = 0;
}
TPolynom TPolynom::operator+(const TPolynom& p)
{
	if (dim != p.dim) throw -1;
	TPolynom add(dim);
	auto i1 = begin();
	auto i2 = p.begin();

	TMonom** addCur = &(add.root);
	TMonom* old = nullptr;

	while (i1 != end() || i2 != p.end())
	{
		if (*i1 > *i2)
		{
			*addCur = new TMonom(**i1);
			(*addCur)->SetLeft(old);
			addCur = &((*addCur)->right);
			old = old->GetRight();
			++i1;
		}
		else if (*i1 < *i2)
		{
			*addCur = new TMonom(**i2);
			(*addCur)->SetLeft(old);
			(*addCur)->SetA(-(*addCur)->GetA());
			addCur = &((*addCur)->right);
			old = old->GetRight();
			++i2;
		}
		else
		{
			*addCur = new TMonom(**i1 + **i2);
			(*addCur)->SetLeft(old);
			addCur = &((*addCur)->right);
			old = old->GetRight();
			++i1;
			++i2;
		}
	}
	while (i1 != end())
	{
		*addCur = new TMonom(**i1);
		(*addCur)->SetLeft(old);
		addCur = &((*addCur)->right);
		old = old->GetRight();
		++i1;
	}
	while (i2 != end())
	{
		*addCur = new TMonom(**i1);
		(*addCur)->SetLeft(old);
		addCur = &((*addCur)->right);
		old = old->GetRight();
		++i2;
	}
}

TPolynom TPolynom::operator-(const TPolynom& p)
{
	return TPolynom();
}

TPolynom TPolynom::operator*(const TPolynom& p)
{
	return TPolynom();
}

TPolynom& TPolynom::operator=(const TPolynom& p)
{
	// TODO: вставьте здесь оператор return
}

TPolynom TPolynom::operator+=(const TMonom& p)
{
	bool f = false;
	if (*root < p)
	{
		TMonom* tmp = new TMonom(p);
		tmp->SetRight(root);
		root->SetLeft(tmp);
	}
	for (auto i : *this)
	{
		if (*i < p)
		{
			f = true;
			TMonom* tmp = new TMonom(p);
			tmp->SetLeft(i->GetLeft());
			tmp->SetRight(i);
			i->GetLeft()->SetRight(tmp);
			i->SetLeft(tmp);
			
		}
		if (*i == p)
		{
			i->SetA(i->GetA() + p.GetA());
		}
	}
	return *this;
}

TPolynom TPolynom::operator-=(const TPolynom& p)
{
	return TPolynom();
}

TPolynom TPolynom::operator*=(const TPolynom& p)
{
	return TPolynom();
}

TPolynom TPolynom::operator+=(const TMonom& p)
{
	return TPolynom();
}

TPolynom TPolynom::operator-=(const TMonom& p)
{
	return TPolynom();
}

TPolynom TPolynom::operator*=(const TMonom& p)
{
	return TPolynom();
}

bool TPolynom::operator>(const TPolynom& p)
{
	return false;
}

bool TPolynom::operator<(const TPolynom& p)
{
	return false;
}

bool TPolynom::operator==(const TPolynom& p)
{
	return false;
}

bool TPolynom::operator!=(const TPolynom& p)
{
	return false;
}

TPolynomIterator TPolynom::begin() const
{
	return TPolynomIterator(*this, root);
}

TPolynomIterator TPolynom::end() const
{
	return TPolynomIterator(*this, nullptr);
}

TMonom* TPolynom::operator[](int i)
{
	return nullptr;
}
