#include <iostream>
#include <typeinfo>
#include <Windows.h>

#include "Pair.h"
#include "FuzzyNumber.h"
#include "Complex.h"

using namespace std;

// Функція виводу, яка отримує параметр БАЗОВОГО класу ЗА ПОСИЛАННЯМ
void printByReference(const Pair& p) {
    // Вивід справжнього типу поліморфного об'єкта (RTTI)
    cout << "Справжній тип: " << typeid(p).name() << endl;

    cout << "Значення: ";
    p.Output(); // Віртуальний виклик функції виводу
    cout << endl << endl;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "========= Тестування FuzzyNumber =========" << endl;
    // Створюємо вказівники на абстрактний клас, але присвоюємо їм конкретні об'єкти
    Pair* f1 = new FuzzyNumber(5, 1, 2);   // Нечітке число: (4, 5, 7)
    Pair* f2 = new FuzzyNumber(3, 0.5, 1); // Нечітке число: (2.5, 3, 4)

    cout << "--- Перше число ---" << endl;
    printByReference(*f1);

    cout << "--- Друге число ---" << endl;
    printByReference(*f2);

    // Демонстрація віртуальних арифметичних операцій
    // Щоб викликати перевантажений оператор, розіменовуємо лівий вказівник
    Pair* fSum = *f1 + f2;
    cout << "Додавання (+): "; fSum->Output(); cout << endl;

    Pair* fSub = *f1 - f2;
    cout << "Віднімання (-): "; fSub->Output(); cout << endl;

    Pair* fMul = *f1 * f2;
    cout << "Множення (*): "; fMul->Output(); cout << endl;

    Pair* fDiv = *f1 / f2;
    cout << "Ділення (/): "; fDiv->Output(); cout << endl;


    cout << "\n========= Тестування Complex =========" << endl;
    Pair* c1 = new Complex(2, 3);
    Pair* c2 = new Complex(1, -1);

    cout << "--- Перше число ---" << endl;
    printByReference(*c1);

    cout << "--- Друге число ---" << endl;
    printByReference(*c2);

    Pair* cSum = *c1 + c2;
    cout << "Додавання (+): "; cSum->Output(); cout << endl;

    Pair* cSub = *c1 - c2;
    cout << "Віднімання (-): "; cSub->Output(); cout << endl;

    Pair* cMul = *c1 * c2;
    cout << "Множення (*): "; cMul->Output(); cout << endl;

    Pair* cDiv = *c1 / c2;
    cout << "Ділення (/): "; cDiv->Output(); cout << endl;


    // Звільнення пам'яті
    delete f1; delete f2; delete fSum; delete fSub; delete fMul; delete fDiv;
    delete c1; delete c2; delete cSum; delete cSub; delete cMul; delete cDiv;

    return 0;
}