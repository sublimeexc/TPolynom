#pragma once
using namespace std;
enum ELevel
{
  TEXT = 0,
  CHAPTER = 1,
  PARAGRAPH = 2,
  WORD = 3,
  LETTER = 4,
  UNDEFINED = 5
};
class INode
{
public:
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
  ELevel GetLevel() = 0;
};