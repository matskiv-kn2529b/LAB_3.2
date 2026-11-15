//////////////////////////////////////////////////////////////////////////////
// Computer.h
// заголовний файл – визначення класу Computer (комп'ютер)
#pragma once
#include "Processor.h"
#include <iostream>
#include <string>
using namespace std;

// Комп'ютер МІСТИТЬ процесор (композиція) і має марку – вказівник на рядок,
// тому потрібні власні деструктор, конструктор копіювання та присвоєння
// (глибоке копіювання рядка).
//
// Деструктор НЕ віртуальний (віртуальність вивчається в наступних темах),
// тому об'єкти похідних класів не слід видаляти через покажчик на Computer.
class Computer
{
    Processor cpu;              // процесор
    char*     brand;            // марка (динамічний рядок)
    double    price;            // ціна, грн

    static char* copyString(const char*);   // створює динамічну копію рядка

public:
    static const int MAX_PRICE = 10000000;  // верхня межа ціни

    // ---- конструктори та деструктор ----
    Computer();                                         // за умовчанням
    Computer(const char*, const Processor&, double);    // ініціалізації: марка, процесор, ціна
    Computer(const char*, int, double);                 // ініціалізації: марка, МГц, ціна
    Computer(const Computer&);                          // копіювання (глибоке)
    ~Computer();

    Computer& operator = (const Computer&);             // присвоєння (глибоке)

    // ---- методи отримання ----
    Processor   getCpu() const;
    const char* getBrand() const;
    double      getPrice() const;

    // ---- методи встановлення (з перевіркою) ----
    void setCpu(const Processor&);
    void setBrand(const char*);
    void setPrice(double);

    // ---- приведення типу та введення / виведення ----
    operator string() const;
    friend ostream& operator << (ostream&, const Computer&);
    friend istream& operator >> (istream&, Computer&);
};

// Функція, що ОТРИМУЄ і ПОВЕРТАЄ об'єкти базового класу (вимога лабораторної).
// Завдяки принципу підстановки сюди можна передати й похідний клас –
// усередині він «зрізається» до Computer.
Computer withPrice(Computer, double);
