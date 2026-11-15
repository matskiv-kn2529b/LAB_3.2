//////////////////////////////////////////////////////////////////////////////
// Processor.h
// заголовний файл – визначення класу Processor (процесор)
#pragma once
#include <iostream>
#include <string>
using namespace std;

class Processor
{
    int power;                          // потужність (тактова частота), МГц

public:
    static const int MAX_POWER = 10000; // верхня межа допустимої частоти

    // ---- конструктори ----
    Processor();                        // за умовчанням (1000 МГц)
    explicit Processor(int);            // ініціалізації
    Processor(const Processor&);        // копіювання
    ~Processor();
    Processor& operator = (const Processor&);   // присвоєння

    // ---- метод доступу (отримання / встановлення) ----
    int  getPower() const;
    void setPower(int);

    // ---- приведення типу та введення / виведення ----
    operator string() const;
    friend ostream& operator << (ostream&, const Processor&);
    friend istream& operator >> (istream&, Processor&);
};
