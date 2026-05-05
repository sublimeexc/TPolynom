#pragma once
#include <vector>
#include <stack>
#include <queue>
#include <list>
#include "Table.h"

template<class KEY, class VAL>
struct TNode
{
	KEY key;
	VAL data;
};

template<class KEY, class VAL>
class TListHashTable : public ITable<KEY, VAL>
{
protected:
	std::vector<std::list<TNode<KEY, VAL>>> data;
	int count;
	int size;

	int Hash(KEY& k);

public:
	TListHashTable(int size = 101);
	TListHashTable(const TListHashTable<KEY, VAL>& p);
	TListHashTable(TListHashTable<KEY, VAL>&& p);
	~TListHashTable();

	virtual VAL& operator[](const KEY index);
	virtual void Add(const KEY _key, const VAL _val);
	virtual void Del(const KEY index);
	virtual VAL Find(const KEY index);
	virtual bool IsEmpty();
	virtual int GetCount();

	virtual ITable<KEY, VAL>& operator=(const ITable<KEY, VAL>& p);
	TListHashTable<KEY, VAL>& operator=(const TListHashTable<KEY, VAL>& p);
	virtual ITable<KEY, VAL>& operator=(ITable<KEY, VAL>&& p);
};

template<class KEY, class VAL>
inline int TListHashTable<KEY, VAL>::Hash(KEY& k)
{
	return std::hash<KEY>{}(k) % size;
}

template<class KEY, class VAL>
inline TListHashTable<KEY, VAL>::TListHashTable(int size)
	: size(size), count(0)
{
	data.resize(size);
}

template<class KEY, class VAL>
inline TListHashTable<KEY, VAL>::TListHashTable(const TListHashTable<KEY, VAL>& p)
	: data(p.data), count(p.count), size(p.size)
{
}

template<class KEY, class VAL>
inline TListHashTable<KEY, VAL>::TListHashTable(TListHashTable<KEY, VAL>&& p)
	: data(std::move(p.data)), count(p.count), size(p.size)
{
	p.count = 0;
	p.size = 0;
}

template<class KEY, class VAL>
inline TListHashTable<KEY, VAL>::~TListHashTable()
{
	data.clear();
	count = 0;
}

template<class KEY, class VAL>
inline VAL& TListHashTable<KEY, VAL>::operator[](const KEY index)
{
	KEY tempKey = index;
	int i = Hash(tempKey);

	// Ищем элемент
	for (auto& node : data[i])
	{
		if (node.key == index)
		{
			return node.data;
		}
	}

	Add(index, VAL());

	for (auto& node : data[i])
	{
		if (node.key == index)
		{
			return node.data;
		}
	}
}

template<class KEY, class VAL>
inline void TListHashTable<KEY, VAL>::Add(const KEY _key, const VAL _val)
{
	KEY tempKey = _key;
	int i = Hash(tempKey);

	for (auto& node : data[i])
	{
		if (node.key == _key)
		{
			node.data = _val;
			return;
		}
	}

	TNode<KEY, VAL> newNode;
	newNode.key = _key;
	newNode.data = _val;
	data[i].push_back(newNode);
	count++;
}

template<class KEY, class VAL>
inline void TListHashTable<KEY, VAL>::Del(const KEY index)
{
	KEY tempKey = index;
	int i = Hash(tempKey);

	for (auto it = data[i].begin(); it != data[i].end(); ++it)
	{
		if (it->key == index)
		{
			data[i].erase(it);
			count--;
			return;
		}
	}
}

template<class KEY, class VAL>
inline VAL TListHashTable<KEY, VAL>::Find(const KEY index)
{
	KEY tempKey = index;
	int i = Hash(tempKey);

	for (auto& node : data[i])
	{
		if (node.key == index)
		{
			return node.data;
		}
	}

	return VAL(); 
}

template<class KEY, class VAL>
inline bool TListHashTable<KEY, VAL>::IsEmpty()
{
	return count == 0;
}

template<class KEY, class VAL>
inline int TListHashTable<KEY, VAL>::GetCount()
{
	return count;
}

template<class KEY, class VAL>
inline ITable<KEY, VAL>& TListHashTable<KEY, VAL>::operator=(const ITable<KEY, VAL>& p)
{
	const TListHashTable<KEY, VAL>* other = dynamic_cast<const TListHashTable<KEY, VAL>*>(&p);
	if (other == nullptr)
	{
		throw - 1;
	}

	if (this == other)
	{
		return *this;
	}

	data = other->data;
	count = other->count;
	size = other->size;

	return *this;
}
template<class KEY, class VAL>
inline TListHashTable<KEY, VAL>& TListHashTable<KEY, VAL>::operator=(const TListHashTable<KEY, VAL>& p)
{
	if (this != &p)
	{
		data = p.data;
		count = p.count;
		size = p.size;
	}
	return *this;
}
template<class KEY, class VAL>
inline ITable<KEY, VAL>& TListHashTable<KEY, VAL>::operator=(ITable<KEY, VAL>&& p)
{
	TListHashTable<KEY, VAL>* other = dynamic_cast<TListHashTable<KEY, VAL>*>(&p);
	if (other == nullptr)
	{
		throw - 1;
	}

	if (this == other)
	{
		return *this;
	}

	data = std::move(other->data);
	count = other->count;
	size = other->size;

	other->count = 0;
	other->size = 0;

	return *this;
}