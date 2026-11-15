//////////////////////////////////////////////////////////////////////////////
// MonitorComputer.h
// заголовний файл – визначення похідного класу MonitorComputer
#pragma once
#include "Computer.h"

// Відкрите успадкування: комп'ютер із монітором «є» комп'ютером,
// до якого додано діагональ монітора
class MonitorComputer : public Computer
{
    double diagonal;                    // діагональ монітора, дюйми

public:
    static const int MIN_DIAGONAL = 5;
    static const int MAX_DIAGONAL = 100;

    // ---- конструктори та деструктор ----
    MonitorComputer();                                              // за умовчанням
    MonitorComputer(const char*, const Processor&, double, double); // марка, процесор, ціна, діагональ
    MonitorComputer(const char*, int, double, double);              // марка, МГц, ціна, діагональ
    MonitorComputer(const Computer&, double);                       // з готового комп'ютера + діагональ
    MonitorComputer(const MonitorComputer&);                        // копіювання
    ~MonitorComputer();

    MonitorComputer& operator = (const MonitorComputer&);

    double getDiagonal() const;
    void   setDiagonal(double);

    void print() const;                                 // функція виведення (за варіантом)

    operator string() const;                            // приховує Computer::operator string
    friend ostream& operator << (ostream&, const MonitorComputer&);
    friend istream& operator >> (istream&, MonitorComputer&);
};
