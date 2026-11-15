//////////////////////////////////////////////////////////////////////////////
// unittest.cpp
// Unit-тести для Лабораторної роботи 3.2 (Native Unit Test Project)

#include "pch.h"
#include "CppUnitTest.h"
#include <cmath>
#include <cstring>

#include "../LAB_3.2/Processor.cpp"
#include "../LAB_3.2/Computer.cpp"
#include "../LAB_3.2/MonitorComputer.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab32
{
    static bool same(double a, double b) { return fabs(a - b) < 1e-9; }

    // ======================================================================
    //                            Processor
    // ======================================================================
    TEST_CLASS(ProcessorTests)
    {
    public:

        TEST_METHOD(DefaultConstructor_Gives1000)
        {
            Processor p;
            Assert::AreEqual(1000, p.getPower());
        }

        TEST_METHOD(InitConstructor_SetsPower)
        {
            Processor p(3200);
            Assert::AreEqual(3200, p.getPower());
        }

        TEST_METHOD(CopyConstructorAndAssignment_CopyPower)
        {
            Processor a(2600);
            Processor b(a);
            Processor c;
            c = a;
            Assert::AreEqual(2600, b.getPower());
            Assert::AreEqual(2600, c.getPower());
        }

        TEST_METHOD(SetPower_AcceptsBoundaryValues)
        {
            Processor p;
            p.setPower(1);
            Assert::AreEqual(1, p.getPower());
            p.setPower(Processor::MAX_POWER);
            Assert::AreEqual(10000, p.getPower());
        }

        TEST_METHOD(StringConversion_ContainsPower)
        {
            Processor p(3200);
            string s = p;
            Assert::IsTrue(s.find("3200") != string::npos);
        }
    };

    // ======================================================================
    //                             Computer
    // ======================================================================
    TEST_CLASS(ComputerTests)
    {
    public:

        TEST_METHOD(DefaultConstructor_GivesValidComputer)
        {
            Computer c;
            Assert::IsTrue(strcmp(c.getBrand(), "Unknown") == 0);
            Assert::AreEqual(1000, c.getCpu().getPower());
            Assert::IsTrue(same(c.getPrice(), 1000.0));
        }

        TEST_METHOD(InitConstructor_WithProcessorObject)
        {
            Computer c("Lenovo", Processor(3200), 32000.5);
            Assert::IsTrue(strcmp(c.getBrand(), "Lenovo") == 0);
            Assert::AreEqual(3200, c.getCpu().getPower());
            Assert::IsTrue(same(c.getPrice(), 32000.5));
        }

        TEST_METHOD(InitConstructor_WithMegahertz)
        {
            Computer c("Dell", 3600, 45000);
            Assert::IsTrue(strcmp(c.getBrand(), "Dell") == 0);
            Assert::AreEqual(3600, c.getCpu().getPower());
            Assert::IsTrue(same(c.getPrice(), 45000));
        }

        TEST_METHOD(CopyConstructor_IsDeep)
        {
            Computer a("Lenovo", 3200, 30000);
            Computer b(a);
            Assert::IsTrue(strcmp(b.getBrand(), "Lenovo") == 0);
            Assert::IsTrue(a.getBrand() != b.getBrand());       // різні блоки пам'яті
            b.setBrand("Acer");                                 // копія змінилась...
            Assert::IsTrue(strcmp(a.getBrand(), "Lenovo") == 0);// ...оригінал – ні
        }

        TEST_METHOD(Assignment_IsDeep)
        {
            Computer a("Lenovo", 3200, 30000);
            Computer b;
            b = a;
            Assert::IsTrue(strcmp(b.getBrand(), "Lenovo") == 0);
            Assert::IsTrue(a.getBrand() != b.getBrand());
            Assert::AreEqual(3200, b.getCpu().getPower());
            Assert::IsTrue(same(b.getPrice(), 30000));
        }

        TEST_METHOD(SelfAssignment_KeepsObjectIntact)
        {
            Computer a("Lenovo", 3200, 30000);
            Computer& ref = a;
            a = ref;                                            // c = c
            Assert::IsTrue(strcmp(a.getBrand(), "Lenovo") == 0);
            Assert::AreEqual(3200, a.getCpu().getPower());
        }

        TEST_METHOD(SetBrand_ReplacesBrand)
        {
            Computer c("Old", 2000, 10000);
            c.setBrand("A much longer brand name");
            Assert::IsTrue(strcmp(c.getBrand(), "A much longer brand name") == 0);
            c.setBrand("X");
            Assert::IsTrue(strcmp(c.getBrand(), "X") == 0);
        }

        TEST_METHOD(SetBrand_OwnPointer_IsSafe)
        {
            Computer c("Lenovo", 3200, 30000);
            c.setBrand(c.getBrand());                           // setBrand(getBrand())
            Assert::IsTrue(strcmp(c.getBrand(), "Lenovo") == 0);
        }

        TEST_METHOD(SetCpu_And_SetPrice_Work)
        {
            Computer c;
            c.setCpu(Processor(2800));
            c.setPrice(15500);
            Assert::AreEqual(2800, c.getCpu().getPower());
            Assert::IsTrue(same(c.getPrice(), 15500));
            c.setPrice(0.01);                                   // найменша допустима ціна
            Assert::IsTrue(same(c.getPrice(), 0.01));
            c.setPrice(Computer::MAX_PRICE);
            Assert::IsTrue(same(c.getPrice(), 10000000));
        }

        TEST_METHOD(StringConversion_ContainsBrandPriceAndCpu)
        {
            Computer c("Lenovo", 3200, 25000);
            string s = c;
            Assert::IsTrue(s.find("Lenovo") != string::npos);
            Assert::IsTrue(s.find("25000.00") != string::npos);
            Assert::IsTrue(s.find("3200") != string::npos);
        }
    };

    // ======================================================================
    //                         MonitorComputer
    // ======================================================================
    TEST_CLASS(MonitorComputerTests)
    {
    public:

        TEST_METHOD(DefaultConstructor_GivesValidObject)
        {
            MonitorComputer m;
            Assert::IsTrue(strcmp(m.getBrand(), "Unknown") == 0);
            Assert::IsTrue(same(m.getDiagonal(), 24.0));
        }

        TEST_METHOD(InitConstructor_SetsAllFields)
        {
            MonitorComputer m("HP", 3600, 28000, 27.5);
            Assert::IsTrue(strcmp(m.getBrand(), "HP") == 0);
            Assert::AreEqual(3600, m.getCpu().getPower());
            Assert::IsTrue(same(m.getPrice(), 28000));
            Assert::IsTrue(same(m.getDiagonal(), 27.5));
        }

        TEST_METHOD(InitConstructor_WithProcessorObject)
        {
            MonitorComputer m("Asus", Processor(3200), 21000, 24);
            Assert::AreEqual(3200, m.getCpu().getPower());
            Assert::IsTrue(same(m.getDiagonal(), 24));
        }

        TEST_METHOD(ConstructorFromComputer_TakesBasePartAndDiagonal)
        {
            Computer base("Dell", 3600, 45000);
            MonitorComputer m(base, 32);
            Assert::IsTrue(strcmp(m.getBrand(), "Dell") == 0);
            Assert::IsTrue(m.getBrand() != base.getBrand());    // марка скопійована глибоко
            Assert::IsTrue(same(m.getDiagonal(), 32));
        }

        TEST_METHOD(CopyConstructor_CopiesBothPartsDeeply)
        {
            MonitorComputer a("HP", 3600, 28000, 27.5);
            MonitorComputer b(a);
            Assert::IsTrue(strcmp(b.getBrand(), "HP") == 0);
            Assert::IsTrue(same(b.getDiagonal(), 27.5));
            Assert::IsTrue(a.getBrand() != b.getBrand());
            b.setBrand("LG");
            b.setDiagonal(34);
            Assert::IsTrue(strcmp(a.getBrand(), "HP") == 0);    // оригінал не змінився
            Assert::IsTrue(same(a.getDiagonal(), 27.5));
        }

        TEST_METHOD(Assignment_CopiesBothPartsDeeply)
        {
            MonitorComputer a("HP", 3600, 28000, 27.5);
            MonitorComputer b;
            b = a;
            Assert::IsTrue(strcmp(b.getBrand(), "HP") == 0);
            Assert::IsTrue(same(b.getDiagonal(), 27.5));
            Assert::IsTrue(a.getBrand() != b.getBrand());
        }

        TEST_METHOD(SetDiagonal_AcceptsBoundaryValues)
        {
            MonitorComputer m;
            m.setDiagonal(MonitorComputer::MIN_DIAGONAL);
            Assert::IsTrue(same(m.getDiagonal(), 5));
            m.setDiagonal(MonitorComputer::MAX_DIAGONAL);
            Assert::IsTrue(same(m.getDiagonal(), 100));
        }

        TEST_METHOD(InheritedSetters_WorkOnDerivedObject)
        {
            MonitorComputer m("HP", 3600, 28000, 27.5);
            m.setPrice(26500);
            m.setBrand("Office PC");
            Assert::IsTrue(same(m.getPrice(), 26500));
            Assert::IsTrue(strcmp(m.getBrand(), "Office PC") == 0);
            Assert::IsTrue(same(m.getDiagonal(), 27.5));        // діагональ не зачеплена
        }

        TEST_METHOD(StringConversion_ContainsBasePartAndDiagonal)
        {
            MonitorComputer m("HP", 3600, 28000, 27.5);
            string s = m;
            Assert::IsTrue(s.find("HP") != string::npos);
            Assert::IsTrue(s.find("3600") != string::npos);
            Assert::IsTrue(s.find("27.5") != string::npos);     // діагональ є лише в похідного
        }

        TEST_METHOD(MonitorString_StartsWithComputerString)
        {
            Computer base("HP", 3600, 28000);
            MonitorComputer m(base, 27.5);
            string sb = base, sm = m;
            Assert::IsTrue(sm.size() > sb.size());
            Assert::IsTrue(sm.find(sb) == 0);
        }
    };

    // ======================================================================
    //                       принцип підстановки
    // ======================================================================
    TEST_CLASS(SubstitutionTests)
    {
    public:

        TEST_METHOD(WithPrice_Computer_ReturnsNewPrice_OriginalUnchanged)
        {
            Computer c("Dell", 3600, 45000);
            Computer r = withPrice(c, 39999);
            Assert::IsTrue(same(r.getPrice(), 39999));
            Assert::IsTrue(strcmp(r.getBrand(), "Dell") == 0);
            Assert::IsTrue(same(c.getPrice(), 45000));          // передача за значенням
            Assert::IsTrue(r.getBrand() != c.getBrand());       // марка скопійована глибоко
        }

        TEST_METHOD(WithPrice_AcceptsMonitorComputer_ReturnsBasePartOnly)
        {
            MonitorComputer m("HP", 3600, 28000, 27.5);
            Computer r = withPrice(m, 25000);                   // підстановка
            Assert::IsTrue(same(r.getPrice(), 25000));
            Assert::IsTrue(strcmp(r.getBrand(), "HP") == 0);
            Assert::IsTrue(same(m.getPrice(), 28000));          // оригінал не змінився
            Assert::IsTrue(same(m.getDiagonal(), 27.5));
        }

        TEST_METHOD(BaseReference_ChangesDerivedObject)
        {
            MonitorComputer m("HP", 3600, 28000, 27.5);
            Computer& ref = m;
            ref.setPrice(26500);
            Assert::IsTrue(same(m.getPrice(), 26500));
            Assert::IsTrue(same(m.getDiagonal(), 27.5));
        }

        TEST_METHOD(BasePointer_ChangesDerivedObject)
        {
            MonitorComputer m("HP", 3600, 28000, 27.5);
            Computer* p = &m;
            p->setBrand("Dell Precision");
            Assert::IsTrue(strcmp(m.getBrand(), "Dell Precision") == 0);
        }

        TEST_METHOD(ArrayOfBasePointers_HoldsBothKinds)
        {
            Computer c("Acer", 2800, 18000);
            MonitorComputer m("HP", 3600, 28000, 27.5);
            Computer* all[2] = { &c, &m };
            double sum = 0;
            for (int i = 0; i < 2; i++)
                sum += all[i]->getPrice();
            Assert::IsTrue(same(sum, 46000));
        }
    };
}
