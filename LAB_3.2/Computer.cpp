//////////////////////////////////////////////////////////////////////////////
// Computer.cpp
// файл реалізації – реалізація методів класу Computer
#include "Computer.h"
#include <sstream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
using namespace std;

const int Computer::MAX_PRICE;

static void fatalComputer(const string& msg)
{
    cerr << "Помилка: " << msg << endl;
    exit(1);
}

// Створює у купі точну копію рядка. Відповідальність за delete[] – на викликачі.
char* Computer::copyString(const char* s)
{
    size_t len = strlen(s);
    char* copy = new char[len + 1];
    memcpy(copy, s, len + 1);                   // разом із завершальним '\0'
    return copy;
}

// ---------------------------------------------------------------------------
//                      конструктори та деструктор
// ---------------------------------------------------------------------------

Computer::Computer() : cpu(), brand(copyString("Unknown")), price(1000.0)
{ }

Computer::Computer(const char* b, const Processor& p, double pr)
    : cpu(p), brand(nullptr), price(1.0)
{
    setBrand(b);                                // перевірки – у методах встановлення
    setPrice(pr);
}

Computer::Computer(const char* b, int mhz, double pr)
    : cpu(mhz), brand(nullptr), price(1.0)      // Processor(mhz) перевіряє частоту
{
    setBrand(b);
    setPrice(pr);
}

// Глибоке копіювання: рядок дублюється, а не лише копіюється вказівник
Computer::Computer(const Computer& r)
    : cpu(r.cpu), brand(copyString(r.brand)), price(r.price)
{ }

Computer::~Computer()
{
    delete[] brand;                             // звільняємо динамічний рядок
}

Computer& Computer::operator = (const Computer& r)
{
    if (this != &r)                             // захист від c = c
    {
        char* copy = copyString(r.brand);       // спочатку копіюємо...
        delete[] brand;                         // ...потім звільняємо старе
        brand = copy;
        cpu   = r.cpu;
        price = r.price;
    }
    return *this;
}

// ---------------------------------------------------------------------------
//                      методи отримання / встановлення
// ---------------------------------------------------------------------------

Processor   Computer::getCpu() const   { return cpu; }
const char* Computer::getBrand() const { return brand; }
double      Computer::getPrice() const { return price; }

void Computer::setCpu(const Processor& p)
{
    cpu = p;
}

// Марка не може бути порожньою (чи складатись лише з пробілів)
void Computer::setBrand(const char* b)
{
    if (b == nullptr)
        fatalComputer("марка комп'ютера не задана (нульовий вказівник)");
    bool blank = true;
    for (const char* c = b; *c != '\0'; c++)
        if (*c != ' ' && *c != '\t')
            blank = false;
    if (blank)
        fatalComputer("марка комп'ютера не може бути порожньою");

    char* copy = copyString(b);                 // копіюємо ДО видалення старого
    delete[] brand;                             // (на випадок setBrand(getBrand()))
    brand = copy;
}

void Computer::setPrice(double p)
{
    if (p <= 0 || p > MAX_PRICE)
        fatalComputer("ціна має бути більшою за 0 і не перевищувати 10 000 000 грн");
    price = p;
}

// ---------------------------------------------------------------------------
//                  приведення типу, введення / виведення
// ---------------------------------------------------------------------------

Computer::operator string() const
{
    stringstream ss;
    ss << "Марка: " << brand
       << ", ціна: " << fixed << setprecision(2) << price << " грн, "
       << string(cpu);
    return ss.str();
}

ostream& operator << (ostream& out, const Computer& r)
{
    return out << string(r);
}

istream& operator >> (istream& in, Computer& r)
{
    string b;
    Processor p;
    double pr = 0;
    cout << " Марка: ";
    in >> ws;
    getline(in, b);                             // марка може містити пробіли
    cout << " Процесор:" << endl;
    in >> p;
    cout << " Ціна (грн): ";
    in >> pr;
    r.setBrand(b.c_str());
    r.setCpu(p);
    r.setPrice(pr);
    return in;
}

// ---------------------------------------------------------------------------
//                          вільна функція
// ---------------------------------------------------------------------------

// Повертає копію комп'ютера з новою ціною. Параметр – за значенням, тому
// оригінал не змінюється (і саме тут працює глибоке копіювання марки).
Computer withPrice(Computer c, double newPrice)
{
    c.setPrice(newPrice);
    return c;
}
