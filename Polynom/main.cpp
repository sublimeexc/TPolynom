#include "TMonom.h"
#include "TPolynom.h"
#include <iostream>
#include <iomanip>
#include <vector>
#include <exception>

// Вспомогательная функция для вывода monom
void printMonom(const TMonom& m, const std::string& prefix = "") {
    std::cout << prefix << "coef=" << m.GetA() << ", degrees=[";
    const auto& degrees = m.GetT();
    for (size_t i = 0; i < degrees.size(); ++i) {
        std::cout << degrees[i];
        if (i < degrees.size() - 1) std::cout << ", ";
    }
    std::cout << "]";
}

// Вспомогательная функция для вывода polynom
void printPolynom(const TPolynom& p, const std::string& name = "Polynom") {
    std::cout << name << " (dim=" << p.GetDim() << ", size=" << p.GetSize() << "):\n";
    int index = 0;
    for (auto it = p.begin(); it != p.end(); ++it) {
        std::cout << "  [" << index++ << "] ";
        printMonom(*it);
        std::cout << "\n";
    }
    if (p.GetSize() == 0) {
        std::cout << "  <empty>\n";
    }
}

// Тест 1: Конструкторы TMonom
void testMonomConstructors() {
    std::cout << "\n=== TEST 1: TMonom Constructors ===\n";

    // Конструктор по умолчанию
    TMonom m1;
    std::cout << "m1 (default): ";
    printMonom(m1);
    std::cout << "\n";

    // Конструктор с размерностью
    TMonom m2(3);
    std::cout << "m2 (dim=3): ";
    printMonom(m2);
    std::cout << "\n";

    // Конструктор с initializer_list
    TMonom m3({ 2.0, 1.0, 3.0 }, 5.0);
    std::cout << "m3 ({2,1,3}, coef=5): ";
    printMonom(m3);
    std::cout << "\n";

    // Конструктор копирования
    TMonom m4(m3);
    std::cout << "m4 (copy of m3): ";
    printMonom(m4);
    std::cout << "\n";

    // Проверка независимости копии
    m4.SetA(10.0);
    std::cout << "After m4.SetA(10):\n";
    std::cout << "  m3: "; printMonom(m3); std::cout << "\n";
    std::cout << "  m4: "; printMonom(m4); std::cout << "\n";
}

// Тест 2: Операторы TMonom
void testMonomOperators() {
    std::cout << "\n=== TEST 2: TMonom Operators ===\n";

    TMonom m1({ 2.0, 1.0, 3.0 }, 5.0);
    TMonom m2({ 2.0, 1.0, 3.0 }, 3.0);  // Те же степени
    TMonom m3({ 1.0, 2.0, 3.0 }, 4.0);  // Другие степени

    std::cout << "m1: "; printMonom(m1); std::cout << "\n";
    std::cout << "m2: "; printMonom(m2); std::cout << "\n";
    std::cout << "m3: "; printMonom(m3); std::cout << "\n\n";

    // Оператор ==
    std::cout << "m1 == m2: " << (m1 == m2 ? "true" : "false") << "\n";
    std::cout << "m1 == m3: " << (m1 == m3 ? "true" : "false") << "\n";

    // Оператор !=
    std::cout << "m1 != m2: " << (m1 != m2 ? "true" : "false") << "\n";
    std::cout << "m1 != m3: " << (m1 != m3 ? "true" : "false") << "\n";

    // Операторы сравнения
    TMonom m4({ 2.0, 1.0, 2.0 }, 1.0);
    TMonom m5({ 2.0, 1.0, 4.0 }, 1.0);
    std::cout << "\nComparison tests:\n";
    std::cout << "m4 ({2,1,2}) > m5 ({2,1,4}): " << (m4 > m5 ? "true" : "false") << "\n";
    std::cout << "m4 < m5: " << (m4 < m5 ? "true" : "false") << "\n";

    // Оператор сложения
    try {
        TMonom sum = m1 + m2;
        std::cout << "\nm1 + m2 = "; printMonom(sum); std::cout << "\n";
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }

    // Оператор вычитания
    try {
        TMonom diff = m1 - m2;
        std::cout << "m1 - m2 = "; printMonom(diff); std::cout << "\n";
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }

    // Оператор умножения
    try {
        TMonom prod = m1 * m3;
        std::cout << "m1 * m3 = "; printMonom(prod); std::cout << "\n";
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }

    // Оператор присваивания
    TMonom m6;
    m6 = m1;
    std::cout << "\nm6 = m1: "; printMonom(m6); std::cout << "\n";
}

// Тест 3: Конструкторы TPolynom
void testPolynomConstructors() {
    std::cout << "\n=== TEST 3: TPolynom Constructors ===\n";

    // Конструктор по умолчанию
    TPolynom p1;
    std::cout << "p1 (default):\n";
    printPolynom(p1, "p1");

    // Конструктор с размерностью
    TPolynom p2(3);
    std::cout << "\np2 (dim=3):\n";
    printPolynom(p2, "p2");

    // Создадим полином с мономами
    TPolynom p3(3);
    p3 += TMonom({ 2.0, 1.0, 3.0 }, 5.0);
    p3 += TMonom({ 1.0, 2.0, 1.0 }, 3.0);
    p3 += TMonom({ 0.0, 0.0, 2.0 }, 7.0);
    std::cout << "\np3 (with monoms):\n";
    printPolynom(p3, "p3");

    // Конструктор копирования
    TPolynom p4(p3);
    std::cout << "\np4 (copy of p3):\n";
    printPolynom(p4, "p4");

    // Проверка независимости копии
    p4 += TMonom({ 3.0, 0.0, 0.0 }, 2.0);
    std::cout << "\nAfter adding monom to p4:\n";
    printPolynom(p3, "p3 (unchanged)");
    printPolynom(p4, "p4 (changed)");

    // Move конструктор
    TPolynom p5(std::move(p4));
    std::cout << "\nAfter move p4 -> p5:\n";
    printPolynom(p4, "p4 (moved-from, should be empty)");
    printPolynom(p5, "p5 (moved-to)");
}

// Тест 4: Операторы += для TPolynom
void testPolynomPlusEquals() {
    std::cout << "\n=== TEST 4: TPolynom += Operators ===\n";

    TPolynom p(3);
    std::cout << "Initial empty polynomial:\n";
    printPolynom(p, "p");

    // Добавление мономов
    std::cout << "\nAdding monoms:\n";
    p += TMonom({ 2.0, 1.0, 3.0 }, 5.0);
    std::cout << "After += {2,1,3}*5:\n";
    printPolynom(p, "p");

    p += TMonom({ 1.0, 2.0, 1.0 }, 3.0);
    std::cout << "\nAfter += {1,2,1}*3:\n";
    printPolynom(p, "p");

    p += TMonom({ 0.0, 0.0, 2.0 }, 7.0);
    std::cout << "\nAfter += {0,0,2}*7:\n";
    printPolynom(p, "p");

    // Добавление монома с существующими степенями
    std::cout << "\nAdding monom with existing degrees:\n";
    p += TMonom({ 2.0, 1.0, 3.0 }, 2.0);
    std::cout << "After += {2,1,3}*2 (should combine):\n";
    printPolynom(p, "p");

    // Оператор -=
    std::cout << "\nTesting -= operator:\n";
    p -= TMonom({ 2.0, 1.0, 3.0 }, 7.0);  // Должен удалить моном
    std::cout << "After -= {2,1,3}*7:\n";
    printPolynom(p, "p");
}

// Тест 5: Арифметические операции с полиномами
void testPolynomArithmetic() {
    std::cout << "\n=== TEST 5: TPolynom Arithmetic ===\n";

    // Создадим два полинома
    TPolynom p1(3), p2(3);

    p1 += TMonom({ 2.0, 1.0, 3.0 }, 5.0);
    p1 += TMonom({ 1.0, 2.0, 1.0 }, 3.0);
    p1 += TMonom({ 0.0, 0.0, 2.0 }, 7.0);

    p2 += TMonom({ 2.0, 1.0, 3.0 }, 2.0);
    p2 += TMonom({ 3.0, 0.0, 1.0 }, 4.0);
    p2 += TMonom({ 1.0, 1.0, 1.0 }, 6.0);

    std::cout << "p1:\n";
    printPolynom(p1, "p1");
    std::cout << "\np2:\n";
    printPolynom(p2, "p2");

    // Оператор +
    TPolynom sum = p1 + p2;
    std::cout << "\np1 + p2:\n";
    printPolynom(sum, "sum");

    // Оператор -
    TPolynom diff = p1 - p2;
    std::cout << "\np1 - p2:\n";
    printPolynom(diff, "diff");

    // Оператор *
    TPolynom prod = p1 * p2;
    std::cout << "\np1 * p2:\n";
    printPolynom(prod, "prod");

    // Операторы += и -= с полиномами
    TPolynom p3 = p1;
    p3 += p2;
    std::cout << "\np3 = p1; p3 += p2:\n";
    printPolynom(p3, "p3");
}

// Тест 6: Итераторы
void testIterators() {
    std::cout << "\n=== TEST 6: Iterators ===\n";

    TPolynom p(3);
    p += TMonom({ 2.0, 1.0, 3.0 }, 5.0);
    p += TMonom({ 1.0, 2.0, 1.0 }, 3.0);
    p += TMonom({ 0.0, 0.0, 2.0 }, 7.0);
    p += TMonom({ 3.0, 1.0, 0.0 }, 2.0);

    std::cout << "Polynomial with 4 monoms:\n";
    printPolynom(p, "p");

    // Range-based for loop
    std::cout << "\nIterating with range-based for:\n";
    int i = 0;
    for (const auto& monom : p) {
        std::cout << "  monom[" << i++ << "]: ";
        printMonom(monom);
        std::cout << "\n";
    }

    // Ручной итератор
    std::cout << "\nManual iterator usage:\n";
    for (auto it = p.begin(); it != p.end(); ++it) {
        std::cout << "  iterator -> ";
        printMonom(*it);
        std::cout << "\n";
    }

    // Модификация через итератор
    std::cout << "\nModifying through iterator:\n";
    auto it = p.begin();
    ++it; // пропускаем первый
    it->SetA(100.0);
    std::cout << "After setting second monom's coefficient to 100:\n";
    printPolynom(p, "p");
}

// Тест 7: Оператор []
void testSubscriptOperator() {
    std::cout << "\n=== TEST 7: Operator[] ===\n";

    TPolynom p(3);
    p += TMonom({ 2.0, 1.0, 3.0 }, 5.0);
    p += TMonom({ 1.0, 2.0, 1.0 }, 3.0);
    p += TMonom({ 0.0, 0.0, 2.0 }, 7.0);

    std::cout << "Polynomial:\n";
    printPolynom(p, "p");

    std::cout << "\nAccessing by index:\n";
    for (int i = 0; i < 3; ++i) {
        TMonom* m = p[i];
        if (m) {
            std::cout << "  p[" << i << "] = ";
            printMonom(*m);
            std::cout << "\n";
        }
    }

    // Несуществующий индекс
    TMonom* m = p[10];
    std::cout << "  p[10] = " << (m ? "exists" : "nullptr") << "\n";

    // Модификация через []
    TMonom* m2 = p[1];
    if (m2) {
        m2->SetA(42.0);
        std::cout << "\nAfter p[1].SetA(42):\n";
        printPolynom(p, "p");
    }
}

// Тест 8: Операторы сравнения полиномов
void testPolynomComparison() {
    std::cout << "\n=== TEST 8: TPolynom Comparison Operators ===\n";

    TPolynom p1(3), p2(3), p3(3);

    p1 += TMonom({ 2.0, 1.0, 3.0 }, 5.0);
    p1 += TMonom({ 1.0, 2.0, 1.0 }, 3.0);

    p2 += TMonom({ 2.0, 1.0, 3.0 }, 5.0);
    p2 += TMonom({ 1.0, 2.0, 1.0 }, 3.0);

    p3 += TMonom({ 2.0, 1.0, 3.0 }, 5.0);
    p3 += TMonom({ 1.0, 2.0, 1.0 }, 4.0);  // Отличается коэффициент

    std::cout << "p1:\n"; printPolynom(p1, "p1");
    std::cout << "\np2:\n"; printPolynom(p2, "p2");
    std::cout << "\np3:\n"; printPolynom(p3, "p3");

    std::cout << "\np1 == p2: " << (p1 == p2 ? "true" : "false") << "\n";
    std::cout << "p1 == p3: " << (p1 == p3 ? "true" : "false") << "\n";
    std::cout << "p1 != p2: " << (p1 != p2 ? "true" : "false") << "\n";
    std::cout << "p1 != p3: " << (p1 != p3 ? "true" : "false") << "\n";
}

// Тест 9: Оператор *= с мономом
void testMultiplyByMonom() {
    std::cout << "\n=== TEST 9: TPolynom *= TMonom ===\n";

    TPolynom p(3);
    p += TMonom({ 2.0, 1.0, 3.0 }, 5.0);
    p += TMonom({ 1.0, 2.0, 1.0 }, 3.0);

    std::cout << "Original polynomial:\n";
    printPolynom(p, "p");

    TMonom m({ 1.0, 1.0, 1.0 }, 2.0);
    std::cout << "\nMultiplying by monom: "; printMonom(m); std::cout << "\n";

    p *= m;
    std::cout << "\nResult:\n";
    printPolynom(p, "p");
}

// Тест 10: Обработка исключений
void testExceptions() {
    std::cout << "\n=== TEST 10: Exception Handling ===\n";

    TPolynom p1(2), p2(3);  // Разные размерности

    std::cout << "p1 (dim=2), p2 (dim=3)\n";

    try {
        std::cout << "Trying p1 + p2...\n";
        TPolynom p3 = p1 + p2;
    }
    catch (const std::exception& e) {
        std::cout << "  Caught exception: " << e.what() << "\n";
    }

    try {
        std::cout << "\nTrying to create monom with dim=0...\n";
        TMonom m(0);
    }
    catch (const std::exception& e) {
        std::cout << "  Caught exception: " << e.what() << "\n";
    }

    TMonom m1({ 1.0, 2.0 }, 5.0);
    TMonom m2({ 1.0, 3.0 }, 3.0);

    try {
        std::cout << "\nTrying to add monoms with different degrees...\n";
        TMonom m3 = m1 + m2;
    }
    catch (const std::exception& e) {
        std::cout << "  Caught exception: " << e.what() << "\n";
    }
}

// Главная функция тестирования
int main() {
    std::cout << "========================================\n";
    std::cout << "      POLYNOM CLASS TEST SUITE\n";
    std::cout << "========================================\n";

    try {
        testMonomConstructors();
        testMonomOperators();
        testPolynomConstructors();
        testPolynomPlusEquals();
        testPolynomArithmetic();
        testIterators();
        testSubscriptOperator();
        testPolynomComparison();
        testMultiplyByMonom();
        testExceptions();

        std::cout << "\n========================================\n";
        std::cout << "         ALL TESTS COMPLETED\n";
        std::cout << "========================================\n";

    }
    catch (const std::exception& e) {
        std::cerr << "\nUNHANDLED EXCEPTION: " << e.what() << "\n";
        return 1;
    }
    catch (...) {
        std::cerr << "\nUNKNOWN EXCEPTION\n";
        return 1;
    }

    return 0;
}