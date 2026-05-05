#pragma once

#include "TNode.h"
#include <stack>
#include <string>

class TText : public INode
{
protected:
  ELevel level = UNDEFINED;
  char data = 0;
  INode* left = nullptr;
  INode* right = nullptr;
  INode* down = nullptr;
  INode* parent = nullptr;
  string properties = "";

public:
  TText(ELevel _level);
  TText(string _data);
  TText(char _data);
  TText(const TText& p);
  ~TText();


  virtual string ToString();
  virtual INode* Clone();
  virtual ELevel GetLevel();
  virtual INode* GetLeft();
  virtual INode* GetRight();
  virtual INode* GetDown();
  virtual INode* GetParent();
  virtual string GetProperties();
  virtual void SetProperties(string prop);
  virtual INode& Find(string prop);

  virtual void SetLeft(INode* p);
  virtual void SetRight(INode* p);
  virtual void SetDown(INode* p);
  virtual void SetParent(INode* p);

};

TText::TText(ELevel _level)
{
}

TText::TText(string _data)
{
}

TText::TText(char _data)
{
}

TText::TText(const TText& p)
{
  level = p.level;
  data = p.data;
  properties = p.properties;
  if (p.down == nullptr && p.right == nullptr && p.left == nullptr)
    return;
  stack<INode*> s1, s2;
  s1.push(this);
  s2.push(const_cast<TText*>(&p));

  while (!s2.empty())
  {
    INode* cur_src = s2.top();
    INode* cur_this = s1.top();
    s2.pop();
    s1.pop();

    // Копируем down (вложенный узел)
    if (cur_src->down != nullptr)
    {
      INode* new_down = new INode(*(INode*)cur_src->down);  // рекурсивный вызов конструктора копирования
      cur_this->down = new_down;
      new_down->parent = cur_this;

      s1.push(new_down);
      s2.push(cur_src->down);
    }

    // Копируем right (следующий узел на том же уровне)
    if (cur_src->right != nullptr)
    {
      INode* new_right = new INode(*(INode*)cur_src->right);
      cur_this->right = new_right;
      new_right->parent = cur_this->parent;

      s1.push(new_right);
      s2.push(cur_src->right);
    }
  }
}

TText::~TText()
{
}

string TText::ToString()
{
  return string();
}

INode* TText::Clone()
{
  return nullptr;
}

inline ELevel TText::GetLevel()
{
  return ELevel();
}

INode* TText::GetLeft()
{
  return nullptr;
}

INode* TText::GetRight()
{
  return nullptr;
}

INode* TText::GetDown()
{
  return nullptr;
}

INode* TText::GetParent()
{
  return nullptr;
}

string TText::GetProperties()
{
  return string();
}

void TText::SetProperties(string prop)
{
}

INode& TText::Find(string prop)
{
  // TODO: вставьте здесь оператор return
}

void TText::SetLeft(INode* p)
{
}

void TText::SetRight(INode* p)
{
}

void TText::SetDown(INode* p)
{
}

inline void TText::SetParent(INode* p)
{
}


