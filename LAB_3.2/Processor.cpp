//////////////////////////////////////////////////////////////////////////////
// Processor.cpp
// файл реалізації – реалізація методів класу Processor
#include "Processor.h"
#include <sstream>
#include <cstdlib>
using namespace std;

const int Processor::MAX_POWER;

// Фатальна помилка: повідомлення + завершення роботи (вимога лабораторної)
static void fatalProcessor(const string& msg)
{
    cerr << "Помилка: " << msg << endl;
    exit(1);
}

Processor::Processor() : power(1000)
{ }

Processor::Processor(int p) : power(1000)
{
    setPower(p);                        // уся перевірка – в методі встановлення
}

Processor::Processor(const Processor& r) : power(r.power)
{ }

Processor::~Processor()
{ }

Processor& Processor::operator = (const Processor& r)
{
    power = r.power;
    return *this;
}

int Processor::getPower() const
{
    return power;
}

void Processor::setPower(int p)
{
    if (p < 1 || p > MAX_POWER)
        fatalProcessor("потужність процесора має бути від 1 до 10000 МГц");
    power = p;
}

Processor::operator string() const
{
    stringstream ss;
    ss << "Процесор: " << power << " МГц";
    return ss.str();
}

ostream& operator << (ostream& out, const Processor& r)
{
    return out << string(r);            // формат визначено лише в operator string()
}

istream& operator >> (istream& in, Processor& r)
{
    int p = 0;
    cout << "  Потужність (МГц): ";
    in >> p;
    r.setPower(p);                      // проходить перевірку
    return in;
}
