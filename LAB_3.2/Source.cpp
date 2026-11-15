//////////////////////////////////////////////////////////////////////////////
// Source.cpp
// головний файл проекту – функція main
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif
#include <iostream>
#include "MonitorComputer.h"
using namespace std;

// Налаштування консолі, щоб кирилиця виводилась нормально
void setupConsole()
{
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif
}

int main()
{
    setupConsole();
    cout << "=== Лабораторна робота 3.2: Processor, Computer, MonitorComputer ===" << endl << endl;

    // ---------- 1. Processor ----------
    cout << "--- 1. Processor ---" << endl;
    Processor p1;                               // за умовчанням
    Processor p2(3200);                         // ініціалізації
    Processor p3(p2);                           // копіювання
    cout << "p1: " << p1 << endl;
    cout << "p2: " << p2 << endl;
    cout << "p3: " << p3 << endl;
    p1.setPower(2400);
    cout << "p1.setPower(2400) -> getPower() = " << p1.getPower() << " МГц" << endl << endl;

    // ---------- 2. Computer: створення ----------
    cout << "--- 2. Computer: створення об'єктів ---" << endl;
    Computer c1;                                        // за умовчанням
    Computer c2("Lenovo ThinkPad", p2, 32000.50);       // марка, Processor, ціна
    Computer c3("Dell XPS", 3600, 45000);               // марка, МГц, ціна
    Computer c4(c2);                                    // копіювання
    Computer c5 = c3;                                   // теж копіювання
    Computer c6;
    c6 = c2;                                            // присвоєння
    cout << "c1: " << c1 << endl;
    cout << "c2: " << c2 << endl;
    cout << "c3: " << c3 << endl << endl;

    // ---------- 3. Глибоке копіювання ----------
    cout << "--- 3. Глибоке копіювання марки ---" << endl;
    c4.setBrand("Lenovo IdeaPad");                      // змінюємо лише копію
    cout << "c2 (оригінал): " << c2.getBrand() << endl;
    cout << "c4 (копія):    " << c4.getBrand() << endl;
    cout << "Вказівники на марки різні: "
         << (c2.getBrand() != c4.getBrand() ? "так" : "ні") << endl << endl;

    // ---------- 4. MonitorComputer: створення ----------
    cout << "--- 4. MonitorComputer: створення об'єктів ---" << endl;
    MonitorComputer m1;                                         // за умовчанням
    MonitorComputer m2("HP Pavilion", 3600, 28000, 27.5);       // марка, МГц, ціна, діагональ
    MonitorComputer m3("Asus", p2, 21000, 24);                  // марка, Processor, ціна, діагональ
    MonitorComputer m4(c3, 32);                                 // з готового комп'ютера
    MonitorComputer m5(m2);                                     // копіювання
    MonitorComputer m6;
    m6 = m3;                                                    // присвоєння
    cout << "m1: " << m1 << endl;
    cout << "m2: " << m2 << endl;
    cout << "m4: " << m4 << endl << endl;

    // ---------- 5. Масиви об'єктів ----------
    cout << "--- 5. Масиви об'єктів ---" << endl;
    Processor pa[2] = { Processor(1800), Processor(2600) };
    Computer arr1[2];                                           // статичний
    Computer arr2[2] = { Computer("Acer", 2800, 18000), Computer("MSI", 4000, 52000) };
    Computer* arr3 = new Computer[2];                           // динамічний
    arr3[0] = Computer("Apple iMac", 3200, 90000);
    MonitorComputer marr[2] = { MonitorComputer("Samsung", 3000, 25000, 27),
                                MonitorComputer("LG", 3400, 30000, 34) };
    MonitorComputer* mdyn = new MonitorComputer[2];
    mdyn[1] = MonitorComputer("Philips", 2700, 20000, 22);
    cout << "pa[1]:   " << pa[1] << endl;
    cout << "arr2[1]: " << arr2[1] << endl;
    cout << "arr3[0]: " << arr3[0] << endl;
    cout << "marr[1]: " << marr[1] << endl;
    cout << "mdyn[1]: " << mdyn[1] << endl << endl;
    delete[] arr3;                                              // звільняємо пам'ять
    delete[] mdyn;

    // ---------- 6. Методи отримання, встановлення, print ----------
    cout << "--- 6. Методи отримання / встановлення / print ---" << endl;
    c1.setBrand("Home PC");
    c1.setCpu(Processor(2200));
    c1.setPrice(15500);
    cout << "c1: марка = " << c1.getBrand() << ", процесор = " << c1.getCpu().getPower()
         << " МГц, ціна = " << c1.getPrice() << " грн" << endl;
    m1.setBrand("Office PC");                   // успадкований метод
    m1.setDiagonal(19);
    cout << "m1: діагональ = " << m1.getDiagonal() << ", марка = " << m1.getBrand() << endl;
    cout << "m1.print(): ";
    m1.print();
    string s = m2;                              // приведення типу до рядка
    cout << "string(m2) = " << s << endl << endl;

    // ---------- 7. Принцип підстановки ----------
    cout << "--- 7. Принцип підстановки ---" << endl;
    // а) функція отримує та повертає Computer; передаємо і Computer, і MonitorComputer
    Computer r1 = withPrice(c3, 39999);                 // звичайний комп'ютер
    Computer r2 = withPrice(m2, 25000);                 // монітор «зрізається»
    cout << "withPrice(c3, 39999): " << r1 << endl;
    cout << "withPrice(m2, 25000): " << r2 << "   (монітор відкинуто)" << endl;
    cout << "m2 лишився без змін:  " << m2 << endl;

    // б) посилання на базовий клас вказує на похідний об'єкт
    Computer& ref = m2;
    ref.setPrice(26500);
    cout << "ref.setPrice(26500) змінило сам m2: " << m2 << endl;

    // в) покажчик на базовий клас вказує на похідний об'єкт
    Computer* ptr = &m4;
    ptr->setBrand("Dell Precision");
    cout << "ptr->setBrand(...) змінило m4: " << m4 << endl;
    cout << "через покажчик Computer* видно лише базову частину: " << *ptr << endl;

    // г) масив покажчиків на Computer містить і комп'ютери, і комп'ютери з монітором
    Computer* mixed[3] = { &c1, &m2, &m4 };
    cout << "Масив Computer*:" << endl;
    for (int i = 0; i < 3; i++)
        cout << "  [" << i << "] " << *mixed[i] << endl;
    cout << endl;

    // ---------- 8. Введення з клавіатури ----------
    cout << "--- 8. Введення з клавіатури ---" << endl;
    Computer inC;
    cout << "Введіть комп'ютер:" << endl;
    cin >> inC;
    cout << "Ви ввели: " << inC << endl;
    MonitorComputer inM;
    cout << "Введіть комп'ютер з монітором:" << endl;
    cin >> inM;
    cout << "Ви ввели: " << inM << endl;

    cin.get(); cin.get();
    return 0;
}
