// Unit-тест до лабораторної роботи № 10.2 (рівень В, варіант 6)
// Тестується функція BuildIndexArray (індексне впорядкування масиву структур
// з об'єднаннями): курс (зростання) -> оцінка з математики (зростання)
// -> прізвище (зростання). Сам масив структур змінюватись не повинен.
#include "pch.h"
#include "CppUnitTest.h"
#include "C:\Users\Arseniy\Desktop\Project6\Laba10.2.B\Laba10.2.B\Laba10.2.B.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest10_2_B
{
    TEST_CLASS(UnitTest10_2_B)
    {
    public:

        // створює студента; третя оцінка записується в поле об'єднання,
        // що відповідає спеціальності
        static Student Make(const string prizv, const int kurs, const Specialty spec,
            const int m, const int third)
        {
            Student st;
            st.prizv = prizv;
            st.kurs = kurs;
            st.spec = spec;
            st.fizyka = 4;
            st.matematyka = m;
            switch (spec)
            {
            case KOMP_NAUKY:  st.programuvannya = third;  break;
            case INFORMATYKA: st.chyselni_metody = third; break;
            default:          st.pedagogika = third;
            }
            return st;
        }

        // перевірка порядку індексів за всіма трьома критеріями
        TEST_METHOD(TestBuildIndexArrayOrder)
        {
            const int N = 4;
            Student s[N];
            s[0] = Make("Petrenko", 2, INFORMATYKA, 5, 4);
            s[1] = Make("Bondar", 1, KOMP_NAUKY, 4, 5);
            s[2] = Make("Adamenko", 2, TRUDOVE, 3, 3);
            s[3] = Make("Zinchenko", 1, MAT_EKONOMIKA, 4, 4);

            int* I = BuildIndexArray(s, N);

            // 1 курс, математика 4: Bondar (1), Zinchenko (3) – прізвища за зростанням;
            // 2 курс: математика 3 – Adamenko (2), математика 5 – Petrenko (0)
            Assert::AreEqual(1, I[0]);
            Assert::AreEqual(3, I[1]);
            Assert::AreEqual(2, I[2]);
            Assert::AreEqual(0, I[3]);

            delete[] I;
        }

        // масив структур після індексного впорядкування не змінюється
        TEST_METHOD(TestBuildIndexArrayKeepsOriginal)
        {
            const int N = 3;
            Student s[N];
            s[0] = Make("Petrenko", 2, INFORMATYKA, 5, 4);
            s[1] = Make("Bondar", 1, KOMP_NAUKY, 4, 5);
            s[2] = Make("Adamenko", 2, TRUDOVE, 3, 3);

            int* I = BuildIndexArray(s, N);

            Assert::AreEqual(string("Petrenko"), s[0].prizv);
            Assert::AreEqual(string("Bondar"), s[1].prizv);
            Assert::AreEqual(string("Adamenko"), s[2].prizv);

            delete[] I;
        }

        // однакові курси та оцінки з математики – лише прізвища за зростанням
        TEST_METHOD(TestBuildIndexArraySurnameAscending)
        {
            const int N = 3;
            Student s[N];
            s[0] = Make("Zinchenko", 3, KOMP_NAUKY, 5, 5);
            s[1] = Make("Bondar", 3, INFORMATYKA, 5, 4);
            s[2] = Make("Melnyk", 3, TRUDOVE, 5, 5);

            int* I = BuildIndexArray(s, N);

            Assert::AreEqual(1, I[0]);   // Bondar
            Assert::AreEqual(2, I[1]);   // Melnyk
            Assert::AreEqual(0, I[2]);   // Zinchenko

            delete[] I;
        }
    };
}