#pragma once
#include <vector>
#include <stdexcept>
#include "Table.h"

template<class KEY, class VAL>
class THashTable : public ITable<KEY, VAL>
{
protected:
	std::vector<KEY> keys;
	std::vector<VAL> data;
	int count;
	int size;

	int Hash(KEY& k);
	void Resize(int newSize);

public:
	THashTable(int curSize = 17);
	THashTable(const THashTable<KEY, VAL>& p);
	THashTable(THashTable<KEY, VAL>&& p);
	~THashTable();

	virtual VAL& operator[](const KEY index);
	virtual void Add(const KEY _key, const VAL _val);
	virtual void Del(const KEY index);
	virtual VAL Find(const KEY index);
	virtual bool IsEmpty() const;
	virtual int GetCount() const;

	virtual ITable<KEY, VAL>& operator=(const ITable<KEY, VAL>& p);
	THashTable<KEY, VAL>& operator=(const THashTable<KEY, VAL>& p);
	virtual ITable<KEY, VAL>& operator=(ITable<KEY, VAL>&& p);
};

template<class KEY, class VAL>
inline int THashTable<KEY, VAL>::Hash(KEY& k)
{
	return std::hash<KEY>{}(k) % size;
}

template<class KEY, class VAL>
inline void THashTable<KEY, VAL>::Resize(int newSize)
{
	std::vector<KEY> oldKeys = keys;
	std::vector<VAL> oldData = data;
	int oldSize = size;

	size = newSize;
	keys.clear();
	data.clear();
	keys.resize(size);
	data.resize(size);
	count = 0;

	for (int i = 0; i < oldSize; i++)
	{
		if (oldKeys[i] != KEY())
		{
			Add(oldKeys[i], oldData[i]);
		}
	}
}

template<class KEY, class VAL>
inline THashTable<KEY, VAL>::THashTable(int curSize)
	: size(curSize), count(0)
{
	keys.resize(size);
	data.resize(size);
}

template<class KEY, class VAL>
inline THashTable<KEY, VAL>::THashTable(const THashTable<KEY, VAL>& p)
	: keys(p.keys), data(p.data), count(p.count), size(p.size)
{
}

template<class KEY, class VAL>
inline THashTable<KEY, VAL>::THashTable(THashTable<KEY, VAL>&& p)
	: keys(std::move(p.keys)), data(std::move(p.data)),
	count(p.count), size(p.size)
{
	p.count = 0;
	p.size = 0;
}

template<class KEY, class VAL>
inline THashTable<KEY, VAL>::~THashTable()
{
	keys.clear();
	data.clear();
	count = 0;
	size = 0;
}

template<class KEY, class VAL>
inline VAL& THashTable<KEY, VAL>::operator[](const KEY index)
{
	int i = Hash(const_cast<KEY&>(index));
	int j = i;

	while (keys[i] != KEY() && keys[i] != index)
	{
		i = (i + 1) % size;
		if (i == j)
		{
			throw - 1;
		}
	}

	if (keys[i] == KEY())
	{
		keys[i] = index;
		count++;
	}

	return data[i];
}

template<class KEY, class VAL>
inline void THashTable<KEY, VAL>::Add(const KEY _key, const VAL _val)
{
	// Check load factor and resize if needed (0.75 load factor)
	if (count >= size * 0.75)
	{
		Resize(size * 2);
	}

	int i = Hash(const_cast<KEY&>(_key));
	int j = i;

	// Linear probing for empty slot
	while (keys[i] != KEY() && keys[i] != _key)
	{
		i = (i + 1) % size;
		if (i == j)
		{
			Resize(size * 2);
			Add(_key, _val);
			return;
		}
	}

	keys[i] = _key;
	data[i] = _val;

	if (keys[i] == _key && keys[i] != KEY())
	{
		count++;
	}
}

template<class KEY, class VAL>
inline void THashTable<KEY, VAL>::Del(const KEY index)
{
	int i = Hash(const_cast<KEY&>(index));
	int j = i;

	while (keys[i] != KEY())
	{
		if (keys[i] == index)
		{
			keys[i] = KEY();
			data[i] = VAL();
			count--;

			// Rehash subsequent elements to maintain probe sequence
			int i1 = (i + 1) % size;
			while (keys[i1] != KEY())
			{
				KEY tempKey = keys[i1];
				VAL tempVal = data[i1];
				keys[i1] = KEY();
				data[i1] = VAL();
				count--;
				Add(tempKey, tempVal);
				i1 = (i1 + 1) % size;
			}
			return;
		}
		i = (i + 1) % size;
		if (i == j)
			break;
	}
}

template<class KEY, class VAL>
inline VAL THashTable<KEY, VAL>::Find(const KEY index)
{
	int i = Hash(const_cast<KEY&>(index));
	int j = i;

	while (keys[i] != KEY())
	{
		if (keys[i] == index)
		{
			return data[i];
		}
		i = (i + 1) % size;
		if (i == j)
			break;
	}

	throw std::out_of_range("");
}

template<class KEY, class VAL>
inline bool THashTable<KEY, VAL>::IsEmpty() const
{
	return count == 0;
}

template<class KEY, class VAL>
inline int THashTable<KEY, VAL>::GetCount() const
{
	return count;
}

template<class KEY, class VAL>
inline ITable<KEY, VAL>& THashTable<KEY, VAL>::operator=(const ITable<KEY, VAL>& p)
{
	const THashTable<KEY, VAL>* other = dynamic_cast<const THashTable<KEY, VAL>*>(&p);
	if (other && this != other)
	{
		keys = other->keys;
		data = other->data;
		count = other->count;
		size = other->size;
	}
	return *this;
}

template<class KEY, class VAL>
inline THashTable<KEY, VAL>& THashTable<KEY, VAL>::operator=(const THashTable<KEY, VAL>& p)
{
	if (this != &p)
	{
		keys = p.keys;
		data = p.data;
		count = p.count;
		size = p.size;
	}
	return *this;
}
template<class KEY, class VAL>
inline ITable<KEY, VAL>& THashTable<KEY, VAL>::operator=(ITable<KEY, VAL>&& p)
{
	THashTable<KEY, VAL>* other = dynamic_cast<THashTable<KEY, VAL>*>(&p);
	if (other && this != other)
	{
		keys = std::move(other->keys);
		data = std::move(other->data);
		count = other->count;
		size = other->size;

		other->count = 0;
		other->size = 0;
	}
	return *this;
}