#include "pch.h"
#include "CppUnitTest.h"
#include <sstream> // Для перехоплення консольного виводу
#include <string>
#include "../Laab4.4/FuzzyNumber.cpp"
#include "../Laab4.4/Complex.cpp"
#include "../Laab4.4/FuzzyNumber.h"
#include "../Laab4.4/Complex.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest44
{
    TEST_CLASS(UnitTest44)
    {
    private:
        // Допоміжна функція для перехоплення того, що метод Output() друкує на екран
        string GetOutputString(Pair* p)
        {
            stringstream buffer;
            streambuf* old = cout.rdbuf(buffer.rdbuf()); // Перенаправляємо cout у буфер

            p->Output(); // Викликаємо метод, який щось друкує

            cout.rdbuf(old); // Повертаємо cout до нормального стану
            return buffer.str();
        }

    public:

        // 1. Тестуємо додавання та віднімання комплексних чисел
        TEST_METHOD(TestComplexAdditionAndSubtraction)
        {
            Complex c1(2, 3);   // 2 + 3i
            Complex c2(1, -1);  // 1 - 1i

            // Перевірка додавання: (2+3i) + (1-1i) = 3 + 2i
            Pair* sum = c1 + &c2;
            string sumResult = GetOutputString(sum);
            Assert::AreEqual(string("3 + 2i"), sumResult, L"Помилка в додаванні комплексних чисел");

            // Перевірка віднімання: (2+3i) - (1-1i) = 1 + 4i
            Pair* sub = c1 - &c2;
            string subResult = GetOutputString(sub);
            Assert::AreEqual(string("1 + 4i"), subResult, L"Помилка у відніманні комплексних чисел");

            delete sum; delete sub;
        }

        // 2. Тестуємо множення комплексних чисел
        TEST_METHOD(TestComplexMultiplication)
        {
            Complex c1(2, 3);
            Complex c2(1, -1);

            // Множення: (2+3i) * (1-1i) = (2*1 - 3*(-1)) + (2*(-1) + 3*1)i = 5 + 1i
            Pair* mul = c1 * &c2;
            string mulResult = GetOutputString(mul);
            Assert::AreEqual(string("5 + 1i"), mulResult, L"Помилка в множенні комплексних чисел");

            delete mul;
        }

        // 3. Тестуємо додавання нечітких чисел (FuzzyNumber)
        TEST_METHOD(TestFuzzyNumberAddition)
        {
            // Формат: (x, l, r)
            FuzzyNumber f1(5, 1, 2);   // (5-1, 5, 5+2) -> (4, 5, 7)
            FuzzyNumber f2(3, 0.5, 1); // (3-0.5, 3, 3+1) -> (2.5, 3, 4)

            // Додавання: x = 5+3=8; l = 1+0.5=1.5; r = 2+1=3
            // Результат виводу: (8-1.5, 8, 8+3) -> (6.5, 8, 11)
            Pair* sum = f1 + &f2;
            string sumResult = GetOutputString(sum);

            Assert::AreEqual(string("(6.5, 8, 11)"), sumResult, L"Помилка в додаванні нечітких чисел");

            delete sum;
        }

        // 4. Тестуємо поліморфізм (арифметику через вказівники на абстрактний клас Pair)
        TEST_METHOD(TestPolymorphismArithmetic)
        {
            // Створюємо об'єкти як вказівники на абстрактний базовий клас
            Pair* p1 = new Complex(4, 2);
            Pair* p2 = new Complex(1, 1);

            // Віртуальний виклик оператора +
            // Розіменовуємо p1 (*p1), щоб викликався перевантажений оператор, який приймає вказівник
            Pair* result = *p1 + p2;

            // Очікуємо (4+2i) + (1+1i) = 5 + 3i
            string resultStr = GetOutputString(result);
            Assert::AreEqual(string("5 + 3i"), resultStr, L"Поліморфний виклик оператора + не працює");

            delete p1; delete p2; delete result;
        }
    };
}