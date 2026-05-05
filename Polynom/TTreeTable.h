#pragma once
#include <stack>
#include <queue>
#include "Table.h"

template<class KEY, class VAL>
class TTreeTableIteratorDFSLeft;
template<class KEY, class VAL>
class TTreeTableIteratorDFSRight;
template<class KEY, class VAL>
class TTreeTableIteratorBFSLeft;
template<class KEY, class VAL>
class TTreeTableIteratorBFSRight;
template<class KEY, class VAL>
class TTreeTableIteratorSorted;

template<class KEY, class VAL>
class TreeNode
{
public:
	KEY key;
	VAL data;
	TreeNode* left, * right;
	TreeNode();
	~TreeNode();
	TreeNode(const TreeNode<KEY, VAL>& p);
};

template<class KEY, class VAL>
class TTreeTable : public ITable<KEY, VAL>
{
protected:
	TreeNode<KEY, VAL>* root;

public:
	TTreeTable();
	TTreeTable(const TTreeTable<KEY, VAL>& p);
	TTreeTable(TTreeTable<KEY, VAL>&& p);
	~TTreeTable();

	virtual VAL& operator[](const KEY index);
	virtual void Add(const KEY _key, const VAL _val);
	virtual void Del(const KEY index);
	virtual VAL Find(const KEY index);
	virtual TTreeTableIteratorDFSLeft<KEY, VAL> beginDL();
	virtual TTreeTableIteratorDFSLeft<KEY, VAL> endDL();
	virtual TTreeTableIteratorDFSRight<KEY, VAL> beginDR();
	virtual TTreeTableIteratorDFSRight<KEY, VAL> endDR();
	virtual TTreeTableIteratorBFSLeft<KEY, VAL> beginBL();
	virtual TTreeTableIteratorBFSLeft<KEY, VAL> endBL();
	virtual TTreeTableIteratorBFSRight<KEY, VAL> beginBR();
	virtual TTreeTableIteratorBFSRight<KEY, VAL> endBR();
	virtual TTreeTableIteratorSorted<KEY, VAL> beginS();
	virtual TTreeTableIteratorSorted<KEY, VAL> endS();

	virtual ITable<KEY, VAL>& operator=(const ITable<KEY, VAL>& p);
	virtual ITable<KEY, VAL>& operator=(ITable<KEY, VAL>&& p);

	friend class TTreeTableIteratorDFSLeft<KEY, VAL>;
	friend class TTreeTableIteratorDFSRight<KEY, VAL>;
	friend class TTreeTableIteratorBFSLeft<KEY, VAL>;
	friend class TTreeTableIteratorBFSRight<KEY, VAL>;
	friend class TTreeTableIteratorSorted<KEY, VAL>;
};

template<class KEY, class VAL>
class TTreeTableIteratorDFSLeft
{
protected:
	TTreeTable<KEY, VAL>* table;
	TreeNode<KEY, VAL>* index;
	std::stack<TreeNode<KEY, VAL>*> iterationOrder;

public:
	TTreeTableIteratorDFSLeft(TTreeTable<KEY, VAL>* _table, TreeNode<KEY, VAL>* _index);
	virtual TTreeTableIteratorDFSLeft<KEY, VAL>& operator++();
	virtual VAL& operator*();
	virtual VAL& operator->();
	virtual bool operator==(const TTreeTableIteratorDFSLeft<KEY, VAL>& p);
	virtual bool operator!=(const TTreeTableIteratorDFSLeft<KEY, VAL>& p);
};
template<class KEY, class VAL>
class TTreeTableIteratorDFSRight
{
protected:
	TTreeTable<KEY, VAL>* table;
	TreeNode<KEY, VAL>* index;
	std::stack<TreeNode<KEY, VAL>*> iterationOrder;

public:
	TTreeTableIteratorDFSRight(TTreeTable<KEY, VAL>* _table, TreeNode<KEY, VAL>* _index);
	virtual TTreeTableIteratorDFSRight<KEY, VAL>& operator++();
	virtual VAL& operator*();
	virtual VAL& operator->();
	virtual bool operator==(const TTreeTableIteratorDFSRight<KEY, VAL>& p);
	virtual bool operator!=(const TTreeTableIteratorDFSRight<KEY, VAL>& p);
};
template<class KEY, class VAL>
class TTreeTableIteratorBFSLeft
{
protected:
	TTreeTable<KEY, VAL>* table;
	TreeNode<KEY, VAL>* index;
	std::queue<TreeNode<KEY, VAL>*> iterationOrder;

public:
	TTreeTableIteratorBFSLeft(TTreeTable<KEY, VAL>* _table, TreeNode<KEY, VAL>* _index);
	virtual TTreeTableIteratorBFSLeft<KEY, VAL>& operator++();
	virtual VAL& operator*();
	virtual VAL& operator->();
	virtual bool operator==(const TTreeTableIteratorBFSLeft<KEY, VAL>& p);
	virtual bool operator!=(const TTreeTableIteratorBFSLeft<KEY, VAL>& p);
};
template<class KEY, class VAL>
class TTreeTableIteratorBFSRight
{
protected:
	TTreeTable<KEY, VAL>* table;
	TreeNode<KEY, VAL>* index;
	std::queue<TreeNode<KEY, VAL>*> iterationOrder;

public:
	TTreeTableIteratorBFSRight(TTreeTable<KEY, VAL>* _table, TreeNode<KEY, VAL>* _index);
	virtual TTreeTableIteratorBFSRight<KEY, VAL>& operator++();
	virtual VAL& operator*();
	virtual VAL& operator->();
	virtual bool operator==(const TTreeTableIteratorBFSRight<KEY, VAL>& p);
	virtual bool operator!=(const TTreeTableIteratorBFSRight<KEY, VAL>& p);
};
template<class KEY, class VAL>
class TTreeTableIteratorSorted
{
protected:
	TTreeTable<KEY, VAL>* table;
	TreeNode<KEY, VAL>* index;
	std::stack<TreeNode<KEY, VAL>*> iterationOrder;
	void pushLeftPath(TreeNode<KEY, VAL>* node);

public:
	TTreeTableIteratorSorted(TTreeTable<KEY, VAL>* _table, TreeNode<KEY, VAL>* _index);
	virtual TTreeTableIteratorSorted<KEY, VAL>& operator++();
	virtual VAL& operator*();
	virtual VAL& operator->();
	virtual bool operator==(const TTreeTableIteratorSorted<KEY, VAL>& p);
	virtual bool operator!=(const TTreeTableIteratorSorted<KEY, VAL>& p);
};
template<class KEY, class VAL>
inline TreeNode<KEY, VAL>::TreeNode()
{
	left = nullptr;
	right = nullptr;
}

template<class KEY, class VAL>
inline TreeNode<KEY, VAL>::~TreeNode()
{
}

template<class KEY, class VAL>
inline TreeNode<KEY, VAL>::TreeNode(const TreeNode<KEY, VAL>& p)
{
	key = p.key;
	data = p.data;
	left = p.left;
	right = p.right;
}

template<class KEY, class VAL>
inline TTreeTable<KEY, VAL>::TTreeTable()
{
	root = nullptr;
}

template<class KEY, class VAL>
inline TTreeTable<KEY, VAL>::TTreeTable(const TTreeTable<KEY, VAL>& p)
{
	if (p.root == nullptr)
	{
		root = nullptr;
		return;
	}
	root = new TreeNode<KEY, VAL>;
	root->key = p.root->key;
	root->data = p.root->data;
	std::queue<TreeNode<KEY, VAL>*> q1, q2;
	q1.push(root);
	q2.push(p.root);
	while (!q1.empty)
	{
		if (q2.front()->left != nullptr)
		{
			q1.front()->left = new TreeNode<KEY, VAL>;
			q1.front()->left->key = q2.front()->left->key;
			q1.front()->left->data = q2.front()->left->data;
		}
		if (q2.front()->right != nullptr)
		{
			q1.front()->right = new TreeNode<KEY, VAL>;
			q1.front()->right->key = q2.front()->right->key;
			q1.front()->right->data = q2.front()->right->data;
		}
		TreeNode<KEY, VAL> cur1 = q1.front();
		TreeNode<KEY, VAL> cur2 = q2.front();
		q1.pop();
		q2.pop();
		if (cur1->left != nullptr)
		{
			q1.push(cur1->left);
			q2.push(cur2->left);
		}
		if (cur1->right != nullptr)
		{
			q1.push(cur1->right);
			q2.push(cur2->right);
		}
	}
}

template<class KEY, class VAL>
inline TTreeTable<KEY, VAL>::TTreeTable(TTreeTable<KEY, VAL>&& p)
{
	root = p.root;
	p.root = nullptr;
}

template<class KEY, class VAL>
inline TTreeTable<KEY, VAL>::~TTreeTable()
{
	if (root == nullptr)
	{
		return;
	}
	std::stack<TreeNode<KEY, VAL>*> stack;
	stack.push(root);
	while (!stack.empty())
	{
		TreeNode<KEY, VAL>* cur = stack.top();
		stack.pop();
		if (cur->left != nullptr)
		{
			stack.push(cur->left);
		}
		if (cur->right != nullptr)
		{
			stack.push(cur->right);
		}
		delete cur;
	}
}

template<class KEY, class VAL>
inline VAL& TTreeTable<KEY, VAL>::operator[](const KEY index)
{
	if (root == nullptr)
	{
		root = new TreeNode<KEY, VAL>();
		root->key = index;
		return root->data;
	}

	TreeNode<KEY, VAL>* i = root;

	while (true)
	{
		if (i->key == index) {
			return i->data;
		}
		else if (index < i->key)
		{
			if (i->left != nullptr)
			{
				i = i->left;
			}
			else
			{
				i->left = new TreeNode<KEY, VAL>();
				i->left->key = index;
				return i->left->data;
			}
		}
		else if (index > i->key)
		{
			if (i->right != nullptr)
			{
				i = i->right;
			}
			else
			{
				i->right = new TreeNode<KEY, VAL>();
				i->right->key = index;
				return i->right->data;
			}
		}
	}
}

template<class KEY, class VAL>
inline void TTreeTable<KEY, VAL>::Add(const KEY _key, const VAL _data)
{
	if (root == nullptr)
	{
		root = new TreeNode<KEY, VAL>();
		root->key = _key;
		root->data = _data;
	}
	else
	{
		TreeNode<KEY, VAL>* i = root;

		while (true)
		{
			if (i->key == _key)
			{
				throw -1;
			}
			else if (_key < i->key)
			{
				if (i->left != nullptr)
				{
					i = i->left;
				}
				else
				{
					i->left = new TreeNode<KEY, VAL>();
					i->left->key = _key;
					i->left->data = _data;
					return;
				}
				
			}
			else if (_key > i->key)
			{
				if (i->right != nullptr)
				{
					i = i->right;
				}
				else
				{
					i->right = new TreeNode<KEY, VAL>();
					i->right->key = _key;
					i->right->data = _data;
					return;
				}
			}
		}
	}
}

template<class KEY, class VAL>
inline void TTreeTable<KEY, VAL>::Del(const KEY index)
{
	if (root == nullptr)
	{
		throw - 1;
	}

	TreeNode<KEY, VAL>* i = root;
	TreeNode<KEY, VAL>* parent = nullptr;
	TreeNode<KEY, VAL>* j = nullptr;
	while (true)
	{
		if (i->key == index) {
			if (i == parent->left)
			{
				parent->left = i->right;
			}
			else if (i == parent->right)
			{
				parent->right = i->right;
			}
			j = i->right;
			while (j->left != nullptr)
			{
				j = j->left;
			}
			j->left = i->left;
			delete i;
		}
		else if (index < i->key)
		{
			if (i->left != nullptr)
			{
				parent = i;
				i = i->left;
			}
			else
			{
				throw - 1;
			}
		}
		else if (index > i->key)
		{
			if (i->right != nullptr)
			{
				parent = i;
				i = i->right;
			}
			else
			{
				throw - 1;
			}
		}
	}
}


template<class KEY, class VAL>
inline VAL TTreeTable<KEY, VAL>::Find(const KEY index)
{
	TreeNode<KEY, VAL>* i = root;
	while (i != nullptr)
	{
		if (i->key == index)
		{
			return i->data;
		}
		else if (index < i->key)
		{
			i = i->left;
		}
		else
		{
			i = i->right;
		}
	}
	throw - 1;
}

template<class KEY, class VAL>
inline TTreeTableIteratorDFSLeft<KEY, VAL> TTreeTable<KEY, VAL>::beginDL()
{
	return TTreeTableIteratorDFSLeft<KEY, VAL>(this, root);
}

template<class KEY, class VAL>
inline TTreeTableIteratorDFSLeft<KEY, VAL> TTreeTable<KEY, VAL>::endDL()
{
	return TTreeTableIteratorDFSLeft<KEY, VAL>(this, nullptr);
}

template<class KEY, class VAL>
inline TTreeTableIteratorDFSRight<KEY, VAL> TTreeTable<KEY, VAL>::beginDR()
{
	return TTreeTableIteratorDFSRight<KEY, VAL>(this, root);
}

template<class KEY, class VAL>
inline TTreeTableIteratorDFSRight<KEY, VAL> TTreeTable<KEY, VAL>::endDR()
{
	return TTreeTableIteratorDFSRight<KEY, VAL>(this, nullptr);
}

template<class KEY, class VAL>
inline TTreeTableIteratorBFSLeft<KEY, VAL> TTreeTable<KEY, VAL>::beginBL()
{
	return TTreeTableIteratorBFSLeft<KEY, VAL>(this, root);
}

template<class KEY, class VAL>
inline TTreeTableIteratorBFSLeft<KEY, VAL> TTreeTable<KEY, VAL>::endBL()
{
	return TTreeTableIteratorBFSLeft<KEY, VAL>(this, nullptr);
}

template<class KEY, class VAL>
inline TTreeTableIteratorBFSRight<KEY, VAL> TTreeTable<KEY, VAL>::beginBR()
{
	return TTreeTableIteratorBFSRight<KEY, VAL>(this, root);
}

template<class KEY, class VAL>
inline TTreeTableIteratorBFSRight<KEY, VAL> TTreeTable<KEY, VAL>::endBR()
{
	return TTreeTableIteratorBFSRight<KEY, VAL>(this, nullptr);
}

template<class KEY, class VAL>
inline TTreeTableIteratorSorted<KEY, VAL> TTreeTable<KEY, VAL>::beginS()
{
	return TTreeTableIteratorSorted<KEY, VAL>(this, root);
}

template<class KEY, class VAL>
inline TTreeTableIteratorSorted<KEY, VAL> TTreeTable<KEY, VAL>::endS()
{
	return TTreeTableIteratorSorted<KEY, VAL>(this, nullptr);
}

template<class KEY, class VAL>
inline ITable<KEY, VAL>& TTreeTable<KEY, VAL>::operator=(const ITable<KEY, VAL>& p)
{
	const TTreeTable<KEY, VAL>* other = dynamic_cast<const TTreeTable<KEY, VAL>*>(&p);
	if (other == nullptr)
	{
		throw - 1;
	}

	if (this == other)
	{
		return *this;
	}

	this->~TTreeTable();

	if (other->root == nullptr)
	{
		root = nullptr;
		return *this;
	}

	root = new TreeNode<KEY, VAL>();
	root->key = other->root->key;
	root->data = other->root->data;

	std::queue<TreeNode<KEY, VAL>*> q1, q2;
	q1.push(root);
	q2.push(other->root);

	while (!q1.empty())
	{
		TreeNode<KEY, VAL>* cur1 = q1.front();
		TreeNode<KEY, VAL>* cur2 = q2.front();

		if (cur2->left != nullptr)
		{
			cur1->left = new TreeNode<KEY, VAL>();
			cur1->left->key = cur2->left->key;
			cur1->left->data = cur2->left->data;
			q1.push(cur1->left);
			q2.push(cur2->left);
		}
		if (cur2->right != nullptr)
		{
			cur1->right = new TreeNode<KEY, VAL>();
			cur1->right->key = cur2->right->key;
			cur1->right->data = cur2->right->data;
			q1.push(cur1->right);
			q2.push(cur2->right);
		}

		q1.pop();
		q2.pop();
	}

	return *this;
}

template<class KEY, class VAL>
inline ITable<KEY, VAL>& TTreeTable<KEY, VAL>::operator=(ITable<KEY, VAL>&& p)
{
	TTreeTable<KEY, VAL>* other = dynamic_cast<TTreeTable<KEY, VAL>*>(&p);
	if (other == nullptr)
	{
		throw - 1;
	}

	if (this == other)
	{
		return *this;
	}

	this->~TTreeTable();

	root = other->root;
	other->root = nullptr;

	return *this;
}

template<class KEY, class VAL>
inline TTreeTableIteratorDFSLeft<KEY, VAL>::TTreeTableIteratorDFSLeft(TTreeTable<KEY, VAL>* _table, TreeNode<KEY, VAL>* _index)
{
	table = _table;
	index = _index;
	if (_index != nullptr)
		iterationOrder.push(_index);
}

template<class KEY, class VAL>
inline TTreeTableIteratorDFSLeft<KEY, VAL>& TTreeTableIteratorDFSLeft<KEY, VAL>::operator++()
{
	if (iterationOrder.empty())
	{
		index = nullptr;
		return *this;
	}

	index = iterationOrder.top();
	iterationOrder.pop();

	if (index->right != nullptr)
		iterationOrder.push(index->right);
	if (index->left != nullptr)
		iterationOrder.push(index->left);

	if (!iterationOrder.empty())
		index = iterationOrder.top();
	else
		index = nullptr;

	return *this;
}

template<class KEY, class VAL>
inline VAL& TTreeTableIteratorDFSLeft<KEY, VAL>::operator*()
{
	if (index != nullptr)
		return index->data;
	throw - 1;
}

template<class KEY, class VAL>
inline VAL& TTreeTableIteratorDFSLeft<KEY, VAL>::operator->()
{
	if (index != nullptr)
		return index->data;
	throw - 1;
}

template<class KEY, class VAL>
inline bool TTreeTableIteratorDFSLeft<KEY, VAL>::operator==(const TTreeTableIteratorDFSLeft<KEY, VAL>& p)
{
	return index == p.index;
}

template<class KEY, class VAL>
inline bool TTreeTableIteratorDFSLeft<KEY, VAL>::operator!=(const TTreeTableIteratorDFSLeft<KEY, VAL>& p)
{
	return index != p.index;
}

template<class KEY, class VAL>
inline TTreeTableIteratorDFSRight<KEY, VAL>::TTreeTableIteratorDFSRight(TTreeTable<KEY, VAL>* _table, TreeNode<KEY, VAL>* _index)
{
	table = _table;
	index = _index;
	if (_index != nullptr)
		iterationOrder.push(_index);
}

template<class KEY, class VAL>
inline TTreeTableIteratorDFSRight<KEY, VAL>& TTreeTableIteratorDFSRight<KEY, VAL>::operator++()
{
	if (iterationOrder.empty())
	{
		index = nullptr;
		return *this;
	}
	if (index != nullptr)
	{
		index = iterationOrder.top();
		iterationOrder.pop();
		if (index->left != nullptr)
		{
			iterationOrder.push(index->left);
		}
		if (index->right != nullptr)
		{
			iterationOrder.push(index->right);
		}
		if (!iterationOrder.empty())
			index = iterationOrder.top();
		else
			index = nullptr;
	}
	return *this;
}

template<class KEY, class VAL>
inline VAL& TTreeTableIteratorDFSRight<KEY, VAL>::operator*()
{
	if (index != nullptr)
		return index->data;
	throw - 1;
}

template<class KEY, class VAL>
inline VAL& TTreeTableIteratorDFSRight<KEY, VAL>::operator->()
{
	if (index != nullptr)
		return index->data;
	throw - 1;
}

template<class KEY, class VAL>
inline bool TTreeTableIteratorDFSRight<KEY, VAL>::operator==(const TTreeTableIteratorDFSRight<KEY, VAL>& p)
{
	return index == p.index;
}

template<class KEY, class VAL>
inline bool TTreeTableIteratorDFSRight<KEY, VAL>::operator!=(const TTreeTableIteratorDFSRight<KEY, VAL>& p)
{
	return index != p.index;
}

template<class KEY, class VAL>
inline TTreeTableIteratorBFSLeft<KEY, VAL>::TTreeTableIteratorBFSLeft(TTreeTable<KEY, VAL>* _table, TreeNode<KEY, VAL>* _index)
{
	table = _table;
	index = _index;
	if (_index != nullptr)
		iterationOrder.push(_index);
}

template<class KEY, class VAL>
inline TTreeTableIteratorBFSLeft<KEY, VAL>& TTreeTableIteratorBFSLeft<KEY, VAL>::operator++()
{
	if (iterationOrder.empty())
	{
		index = nullptr;
		return *this;
	}

	index = iterationOrder.front();
	iterationOrder.pop();

	if (index->left != nullptr)
		iterationOrder.push(index->left);
	if (index->right != nullptr)
		iterationOrder.push(index->right);

	if (!iterationOrder.empty())
		index = iterationOrder.front();
	else
		index = nullptr;

	return *this;
}

template<class KEY, class VAL>
inline VAL& TTreeTableIteratorBFSLeft<KEY, VAL>::operator*()
{
	if (index != nullptr)
		return index->data;
	throw - 1;
}

template<class KEY, class VAL>
inline VAL& TTreeTableIteratorBFSLeft<KEY, VAL>::operator->()
{
	if (index != nullptr)
		return index->data;
	throw - 1;
}

template<class KEY, class VAL>
inline bool TTreeTableIteratorBFSLeft<KEY, VAL>::operator==(const TTreeTableIteratorBFSLeft<KEY, VAL>& p)
{
	return index == p.index;
}

template<class KEY, class VAL>
inline bool TTreeTableIteratorBFSLeft<KEY, VAL>::operator!=(const TTreeTableIteratorBFSLeft<KEY, VAL>& p)
{
	return index != p.index;
}

template<class KEY, class VAL>
inline TTreeTableIteratorBFSRight<KEY, VAL>::TTreeTableIteratorBFSRight(TTreeTable<KEY, VAL>* _table, TreeNode<KEY, VAL>* _index)
{
	table = _table;
	index = _index;
	if (_index != nullptr)
		iterationOrder.push(_index);
}

template<class KEY, class VAL>
inline TTreeTableIteratorBFSRight<KEY, VAL>& TTreeTableIteratorBFSRight<KEY, VAL>::operator++()
{
	if (iterationOrder.empty())
	{
		index = nullptr;
		return *this;
	}

	index = iterationOrder.front();
	iterationOrder.pop();

	if (index->right != nullptr)
		iterationOrder.push(index->right);
	if (index->left != nullptr)
		iterationOrder.push(index->left);

	if (!iterationOrder.empty())
		index = iterationOrder.front();
	else
		index = nullptr;

	return *this;
}

template<class KEY, class VAL>
inline VAL& TTreeTableIteratorBFSRight<KEY, VAL>::operator*()
{
	if (index != nullptr)
		return index->data;
	throw - 1;
}

template<class KEY, class VAL>
inline VAL& TTreeTableIteratorBFSRight<KEY, VAL>::operator->()
{
	if (index != nullptr)
		return index->data;
	throw - 1;
}

template<class KEY, class VAL>
inline bool TTreeTableIteratorBFSRight<KEY, VAL>::operator==(const TTreeTableIteratorBFSRight<KEY, VAL>& p)
{
	return index == p.index;
}

template<class KEY, class VAL>
inline bool TTreeTableIteratorBFSRight<KEY, VAL>::operator!=(const TTreeTableIteratorBFSRight<KEY, VAL>& p)
{
	return index != p.index;
}

template<class KEY, class VAL>
inline void TTreeTableIteratorSorted<KEY, VAL>::pushLeftPath(TreeNode<KEY, VAL>* node)
{
	while (node != nullptr)
	{
		iterationOrder.push(node);
		node = node->left;
	}
}

template<class KEY, class VAL>
inline TTreeTableIteratorSorted<KEY, VAL>::TTreeTableIteratorSorted(TTreeTable<KEY, VAL>* _table, TreeNode<KEY, VAL>* _index)
{
	table = _table;
	index = nullptr;
	pushLeftPath(_index);
	if (!iterationOrder.empty())
		index = iterationOrder.top();
}

template<class KEY, class VAL>
inline TTreeTableIteratorSorted<KEY, VAL>& TTreeTableIteratorSorted<KEY, VAL>::operator++()
{
	if (iterationOrder.empty())
	{
		index = nullptr;
		return *this;
	}

	TreeNode<KEY, VAL>* node = iterationOrder.top();
	iterationOrder.pop();

	if (node->right != nullptr)
		pushLeftPath(node->right);

	if (!iterationOrder.empty())
		index = iterationOrder.top();
	else
		index = nullptr;

	return *this;
}

template<class KEY, class VAL>
inline VAL& TTreeTableIteratorSorted<KEY, VAL>::operator*()
{
	if (index != nullptr)
		return index->data;
	throw - 1;
}

template<class KEY, class VAL>
inline VAL& TTreeTableIteratorSorted<KEY, VAL>::operator->()
{
	if (index != nullptr)
		return index->data;
	throw - 1;
}

template<class KEY, class VAL>
inline bool TTreeTableIteratorSorted<KEY, VAL>::operator==(const TTreeTableIteratorSorted<KEY, VAL>& p)
{
	return index == p.index;
}

template<class KEY, class VAL>
inline bool TTreeTableIteratorSorted<KEY, VAL>::operator!=(const TTreeTableIteratorSorted<KEY, VAL>& p)
{
	return index != p.index;
}
