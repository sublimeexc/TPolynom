#pragma once

// Абстрактный класс для итератора таблицы
template<class KEY, class VAL>
class ITableIterator {
public:
  virtual ~ITableIterator() {}

  // Операторы навигации
  virtual ITableIterator<KEY, VAL>& operator++() = 0;
  virtual ITableIterator<KEY, VAL>& operator--() = 0;

  // Операторы доступа к данным
  virtual VAL& operator*() = 0;
  virtual VAL& operator->() = 0;

  // Операторы сравнения
  virtual bool operator==(const ITableIterator<KEY, VAL>& p) = 0;
  virtual bool operator!=(const ITableIterator<KEY, VAL>& p) = 0;

  // Операторы присваивания
  virtual ITableIterator<KEY, VAL>& operator=(const ITableIterator<KEY, VAL>& p) = 0;
  virtual ITableIterator<KEY, VAL>& operator=(ITableIterator<KEY, VAL>&& p) = 0;
};

// Абстрактный класс для таблицы
template<class KEY, class VAL>
class ITable {
public:
  virtual ~ITable() {}

  // Оператор доступа по индексу
  virtual VAL& operator[](const KEY index) = 0;

  // Основные операции с таблицей
  virtual void Add(const KEY _key, const VAL _val) = 0;
  virtual void Del(const KEY index) = 0;
  virtual VAL Find(const KEY index) = 0;

  // Операторы присваивания
  virtual ITable<KEY, VAL>& operator=(const ITable<KEY, VAL>& p) = 0;
  virtual ITable<KEY, VAL>& operator=(ITable<KEY, VAL>&& p) = 0;
};