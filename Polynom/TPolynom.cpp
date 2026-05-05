#include "TPolynom.h"

TPolynom::TPolynom()
{
  dim = 0;
  size = 0;
  root = nullptr;
}

TPolynom::TPolynom(int dim_) : TPolynom()
{
  if (dim_ <= 0) throw -1;
  dim = dim_;
}

TPolynom::TPolynom(const TPolynom& p) : TPolynom(p.dim)
{
  if (p.root)
  {
    root = new TMonom(*p.root);
    size = 1;

    TMonom* current = root;
    TMonom* pCurrent = p.root->GetRight();

    while (pCurrent)
    {
      current->SetRight(new TMonom(*pCurrent));
      current->GetRight()->SetLeft(current);
      current = current->GetRight();
      pCurrent = pCurrent->GetRight();
      size++;
    }
  }
}

TPolynom::TPolynom(TPolynom&& p) noexcept
{
  dim = p.dim;
  size = p.size;
  root = p.root;

  p.dim = 0;
  p.size = 0;
  p.root = nullptr;
}

TPolynom::~TPolynom()
{
  TMonom* current = root;
  while (current)
  {
    TMonom* next = current->GetRight();
    delete current;
    current = next;
  }
  root = nullptr;
  size = 0;
  dim = 0;
}

TPolynom TPolynom::operator+(const TPolynom& p) const
{
  if (dim != p.dim) throw -1;

  TPolynom result(dim);
  TPolynomIterator it1 = begin();
  TPolynomIterator it2 = p.begin();

  while (it1 != end() && it2 != p.end())
  {
    if (*it1 > *it2)
    {
      result += *it1;
      it1++;
    }
    else if (*it1 < *it2)
    {
      result += *it2;
      it2++;
    }
    else
    {
      TMonom sum = *it1 + *it2;
      if (sum.GetA() != 0)
      {
        result += sum;
      }
      it1++;
      it2++;
    }
  }

  while (it1 != end())
  {
    result += *it1;
    it1++;
  }

  while (it2 != p.end())
  {
    result += *it2;
    it2++;
  }

  return result;
}

TPolynom TPolynom::operator-(const TPolynom& p) const
{
  if (dim != p.dim) throw -1;

  TPolynom result(dim);
  TPolynomIterator it1 = begin();
  TPolynomIterator it2 = p.begin();

  while (it1 != end() && it2 != p.end())
  {
    if (*it1 > *it2)
    {
      result += *it1;
      it1++;
    }
    else if (*it1 < *it2)
    {
      TMonom neg = *it2;
      neg.SetA(-neg.GetA());
      result += neg;
      it2++;
    }
    else
    {
      TMonom diff = *it1 - *it2;
      if (diff.GetA() != 0)
      {
        result += diff;
      }
      it1++;
      it2++;
    }
  }

  while (it1 != end())
  {
    result += *it1;
    it1++;
  }

  while (it2 != p.end())
  {
    TMonom neg = *it2;
    neg.SetA(-neg.GetA());
    result += neg;
    it2++;
  }

  return result;
}

TPolynom TPolynom::operator*(const TPolynom& p) const
{
  if (dim != p.dim) throw -1;

  TPolynom result(dim);

  for (TPolynomIterator it1 = begin(); it1 != end(); it1++)
  {
    for (TPolynomIterator it2 = p.begin(); it2 != p.end(); it2++)
    {
      result += (*it1 * *it2);
    }
  }

  return result;
}

TPolynom& TPolynom::operator=(const TPolynom& p)
{
  if (this == &p) return *this;

  TMonom* current = root;
  while (current)
  {
    TMonom* next = current->GetRight();
    delete current;
    current = next;
  }
  root = nullptr;
  size = 0;
  dim = 0;
  dim = p.dim;

  if (p.root)
  {
    root = new TMonom(*p.root);
    size = 1;

    TMonom* current = root;
    TMonom* pCurrent = p.root->GetRight();

    while (pCurrent)
    {
      current->SetRight(new TMonom(*pCurrent));
      current->GetRight()->SetLeft(current);
      current = current->GetRight();
      pCurrent = pCurrent->GetRight();
      size++;
    }
  }

  return *this;
}

TPolynom& TPolynom::operator=(TPolynom&& p) noexcept
{
  if (this == &p) return *this;

  TMonom* current = root;
  while (current)
  {
    TMonom* next = current->GetRight();
    delete current;
    current = next;
  }
  root = nullptr;
  size = 0;
  dim = 0;

  dim = p.dim;
  size = p.size;
  root = p.root;

  p.dim = 0;
  p.size = 0;
  p.root = nullptr;

  return *this;
}

void TPolynom::InsertMonom(const TMonom& m)
{
  if (dim == 0)
  {
    dim = m.GetDim();
  }

  if (m.GetDim() != dim) throw -1;

  if (!root)
  {
    root = new TMonom(m);
    size = 1;
    return;
  }

  TMonom* current = root;
  TMonom* prev = nullptr;

  while (current)
  {
    if (*current == m)
    {
      double newA = current->GetA() + m.GetA();
      if (newA == 0)
      {
        if (prev)
          prev->SetRight(current->GetRight());
        else
          root = current->GetRight();

        if (current->GetRight())
          current->GetRight()->SetLeft(prev);

        delete current;
        size--;
      }
      else
      {
        current->SetA(newA);
      }
      return;
    }
    else if (*current < m)
    {
      TMonom* newNode = new TMonom(m);
      newNode->SetLeft(prev);
      newNode->SetRight(current);

      if (prev)
        prev->SetRight(newNode);
      else
        root = newNode;

      current->SetLeft(newNode);
      size++;
      return;
    }

    prev = current;
    current = current->GetRight();
  }

  TMonom* newNode = new TMonom(m);
  newNode->SetLeft(prev);
  prev->SetRight(newNode);
  size++;
}

TPolynom& TPolynom::operator+=(const TPolynom& p)
{
  *this = *this + p;
  return *this;
}

TPolynom& TPolynom::operator-=(const TPolynom& p)
{
  *this = *this - p;
  return *this;
}

TPolynom& TPolynom::operator*=(const TPolynom& p)
{
  *this = *this * p;
  return *this;
}

TPolynom& TPolynom::operator+=(const TMonom& m)
{
  InsertMonom(m);
  return *this;
}

TPolynom& TPolynom::operator-=(const TMonom& m)
{
  TMonom neg = m;
  neg.SetA(-neg.GetA());
  InsertMonom(neg);
  return *this;
}

TPolynom& TPolynom::operator*=(const TMonom& m)
{
  if (IsEmpty())
  {
    *this += m;
    return *this;
  }
  TPolynom result(dim);
  for (auto& monom : *this)
  {
    result += (monom * m);
  }
  *this = std::move(result);
  return *this;
}

TPolynom TPolynom::Derivative(int respect)
{
  if (respect >= dim || respect < 0) throw - 1;
  TPolynom der;
  TPolynomIterator it1 = begin();
  for (TPolynomIterator it1 = begin(); it1 != end(); it1++)
  {
    TMonom m = *it1;
    m = m.Derivative(respect);
    if (m.a != 0)
      der.InsertMonom(m);
     
  }
  return der;
}

TPolynom TPolynom::Integral(int respect)
{
  if (respect >= dim || respect < 0) throw - 1;
  TPolynom integr;
  TPolynomIterator it1 = begin();
  for (TPolynomIterator it1 = begin(); it1 != end(); it1++)
  {
    TMonom m = *it1;
    m = m.Integral(respect);
    integr.InsertMonom(m);
  }
  TMonom addm(dim);
  integr.InsertMonom(addm);
  return integr;
}

bool TPolynom::operator>(const TPolynom& p) const
{
  if (dim != p.dim) throw -1;
  if (size != p.size) return size > p.size;
  TPolynomIterator it1 = begin();
  TPolynomIterator it2 = p.begin();
  while (it1 != end() && it2 != p.end())
  {
    if (*it1 > *it2) return true;
    if (*it1 < *it2) return false;
    it1++;
    it2++;
  }
  return false;
}

bool TPolynom::operator<(const TPolynom& p) const
{
  return p > *this;
}

bool TPolynom::operator==(const TPolynom& p) const
{
  if (dim != p.dim) return false;
  if (size != p.size) return false;
  TPolynomIterator it1 = begin();
  TPolynomIterator it2 = p.begin();
  while (it1 != end() && it2 != p.end())
  {
    if (*it1 != *it2) return false;
    it1++;
    it2++;
  }
  return true;
}

bool TPolynom::operator!=(const TPolynom& p) const
{
  return !(*this == p);
}

TPolynomIterator TPolynom::begin()
{
  return TPolynomIterator(*this, root);
}

TPolynomIterator TPolynom::end()
{
  return TPolynomIterator(*this, nullptr);
}

const TPolynomIterator TPolynom::begin() const
{
  return TPolynomIterator(*this, root);
}

const TPolynomIterator TPolynom::end() const
{
  return TPolynomIterator(*this, nullptr);
}

TMonom* TPolynom::operator[](int i)
{
  if (i < 0 || i >= static_cast<int>(size)) 
    return nullptr;
  TMonom* current = root;
  for (int index = 0; index < i && current; ++index)
  {
    current = current->GetRight();
  }
  return current;
}

std::istream& operator>>(std::istream& istr, TPolynom& p)
{
  int num;
  std::cout << "Number of monoms in the polynom: ";
  istr >> num;
  if (num <= 0) 
    throw - 1;
  TMonom mainM;
  istr >> mainM;
  p.root = new TMonom(mainM);
  int maindim = mainM.GetDim();
  std::cout << "WARNING: " << maindim << " is the dimension of the polynom. Other dimension of monoms will throw an exception." << std::endl;
  for (int i = 1; i < num; i++)
  {
    TMonom m;
    istr >> m;
    p.InsertMonom(m);
  }
  return istr;
}

std::ostream& operator<<(std::ostream& ostr, const TPolynom& p)
{
  int num = 0;
  for (TPolynomIterator it1 = p.begin(); it1 != p.end(); it1++)
  {
    num++;
  }
  num--;
  for (TPolynomIterator it1 = p.begin(); it1 != p.end(); it1++)
  {
    ostr << *it1;
    if (num > 0)
      ostr << " + ";
    num--;
  }
  return ostr;
}
