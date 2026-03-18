#include "TPolynom.h"
#include <stdexcept>
#include <algorithm>

TPolynom::TPolynom()
{
    dim = 0;
    size = 0;
    root = nullptr;
}

TPolynom::TPolynom(int dim_) : TPolynom()
{
    if (dim_ <= 0) throw std::invalid_argument("Dimension must be positive");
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
    Clear();
}

void TPolynom::Clear()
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
    if (dim != p.dim) throw std::invalid_argument("Dimensions don't match");

    TPolynom result(dim);
    auto it1 = begin();
    auto it2 = p.begin();

    while (it1 != end() && it2 != p.end())
    {
        if (*it1 > *it2)
        {
            result += *it1;
            ++it1;
        }
        else if (*it1 < *it2)
        {
            result += *it2;
            ++it2;
        }
        else
        {
            TMonom sum = *it1 + *it2;
            if (sum.GetA() != 0)
            {
                result += sum;
            }
            ++it1;
            ++it2;
        }
    }

    while (it1 != end())
    {
        result += *it1;
        ++it1;
    }

    while (it2 != p.end())
    {
        result += *it2;
        ++it2;
    }

    return result;
}

TPolynom TPolynom::operator-(const TPolynom& p) const
{
    if (dim != p.dim) throw std::invalid_argument("Dimensions don't match");

    TPolynom result(dim);
    auto it1 = begin();
    auto it2 = p.begin();

    while (it1 != end() && it2 != p.end())
    {
        if (*it1 > *it2)
        {
            result += *it1;
            ++it1;
        }
        else if (*it1 < *it2)
        {
            TMonom neg = *it2;
            neg.SetA(-neg.GetA());
            result += neg;
            ++it2;
        }
        else
        {
            TMonom diff = *it1 - *it2;
            if (diff.GetA() != 0)
            {
                result += diff;
            }
            ++it1;
            ++it2;
        }
    }

    while (it1 != end())
    {
        result += *it1;
        ++it1;
    }

    while (it2 != p.end())
    {
        TMonom neg = *it2;
        neg.SetA(-neg.GetA());
        result += neg;
        ++it2;
    }

    return result;
}

TPolynom TPolynom::operator*(const TPolynom& p) const
{
    if (dim != p.dim) throw std::invalid_argument("Dimensions don't match");

    TPolynom result(dim);

    for (auto it1 = begin(); it1 != end(); ++it1)
    {
        for (auto it2 = p.begin(); it2 != p.end(); ++it2)
        {
            result += (*it1 * *it2);
        }
    }

    return result;
}

TPolynom& TPolynom::operator=(const TPolynom& p)
{
    if (this == &p) return *this;

    Clear();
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

    Clear();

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

    if (m.GetDim() != dim) throw std::invalid_argument("Dimension mismatch");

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
            // Found matching monomial
            double newA = current->GetA() + m.GetA();
            if (newA == 0)
            {
                // Remove monomial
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
            // Insert before current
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

    // Append at the end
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

bool TPolynom::operator>(const TPolynom& p) const
{
    if (dim != p.dim) throw std::invalid_argument("Dimensions don't match");
    if (size != p.size) return size > p.size;

    auto it1 = begin();
    auto it2 = p.begin();

    while (it1 != end() && it2 != p.end())
    {
        if (*it1 > *it2) return true;
        if (*it1 < *it2) return false;
        ++it1;
        ++it2;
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

    auto it1 = begin();
    auto it2 = p.begin();

    while (it1 != end() && it2 != p.end())
    {
        if (*it1 != *it2) return false;
        ++it1;
        ++it2;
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
    if (i < 0 || i >= static_cast<int>(size)) return nullptr;

    TMonom* current = root;
    for (int index = 0; index < i && current; ++index)
    {
        current = current->GetRight();
    }

    return current;
}