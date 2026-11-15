//////////////////////////////////////////////////////////////////////////////
// MonitorComputer.cpp
// файл реалізації – реалізація методів класу MonitorComputer
#include "MonitorComputer.h"
#include <sstream>
#include <iomanip>
#include <cstdlib>
using namespace std;

const int MonitorComputer::MIN_DIAGONAL;
const int MonitorComputer::MAX_DIAGONAL;

static void fatalMonitor(const string& msg)
{
    cerr << "Помилка: " << msg << endl;
    exit(1);
}

// ---------------------------------------------------------------------------
//                      конструктори та деструктор
// ---------------------------------------------------------------------------

// Базову частину будуємо в списку ініціалізації, потім – поле diagonal
MonitorComputer::MonitorComputer() : Computer(), diagonal(24.0)
{ }

MonitorComputer::MonitorComputer(const char* b, const Processor& p, double pr, double d)
    : Computer(b, p, pr), diagonal(24.0)
{
    setDiagonal(d);
}

MonitorComputer::MonitorComputer(const char* b, int mhz, double pr, double d)
    : Computer(b, mhz, pr), diagonal(24.0)
{
    setDiagonal(d);
}

MonitorComputer::MonitorComputer(const Computer& c, double d)
    : Computer(c), diagonal(24.0)
{
    setDiagonal(d);
}

// Копіювання: базову частину (з глибоким копіюванням марки) копіює Computer
MonitorComputer::MonitorComputer(const MonitorComputer& r)
    : Computer(r), diagonal(r.diagonal)
{ }

// Власної динамічної пам'яті тут немає: марку звільнить ~Computer(),
// який викликається автоматично після цього деструктора
MonitorComputer::~MonitorComputer()
{ }

MonitorComputer& MonitorComputer::operator = (const MonitorComputer& r)
{
    Computer::operator = (r);                   // базова частина (глибоко)
    diagonal = r.diagonal;
    return *this;
}

// ---------------------------------------------------------------------------
//                      методи доступу, виведення
// ---------------------------------------------------------------------------

double MonitorComputer::getDiagonal() const
{
    return diagonal;
}

void MonitorComputer::setDiagonal(double d)
{
    if (d < MIN_DIAGONAL || d > MAX_DIAGONAL)
        fatalMonitor("діагональ монітора має бути від 5 до 100 дюймів");
    diagonal = d;
}

// Функція виведення: друкує всі дані об'єкта в консоль
void MonitorComputer::print() const
{
    cout << string(*this) << endl;
}

MonitorComputer::operator string() const
{
    stringstream ss;
    ss << Computer::operator string()           // рядок базової частини
       << ", діагональ монітора: " << fixed << setprecision(1) << diagonal << " дюймів";
    return ss.str();
}

ostream& operator << (ostream& out, const MonitorComputer& r)
{
    return out << string(r);
}

istream& operator >> (istream& in, MonitorComputer& r)
{
    in >> static_cast<Computer&>(r);            // базову частину читає оператор Computer
    double d = 0;
    cout << " Діагональ монітора (дюймів): "; in >> d;
    r.setDiagonal(d);
    return in;
}
