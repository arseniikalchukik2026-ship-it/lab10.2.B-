// Лабораторна робота № 10.2
// Впорядкування та бінарний пошук в масиві структур з об'єднаннями (варіант 6, рівень B)
//
// Фізичне впорядкування:  курс (зростання) -> оцінка з математики (зростання)
//                         -> прізвище (СПАДАННЯ)
// Індексне впорядкування: курс (зростання) -> оцінка з математики (зростання)
//                         -> прізвище (зростання)
// Бінарний пошук: студент з вказаним прізвищем, на вказаному курсі
//                 і з вказаною оцінкою з математики
#include <iostream>
#include <iomanip>
#include <string>
#include <Windows.h>               // забезпечення відображення кирилиці
using namespace std;

enum Specialty { KOMP_NAUKY, INFORMATYKA, MAT_EKONOMIKA, FIZ_INFORMATYKA, TRUDOVE };

struct Student
{
    string    prizv;               // прізвище
    int       kurs;                // курс
    Specialty spec;                // спеціальність
    int       fizyka;              // оцінка з фізики
    int       matematyka;          // оцінка з математики
    union                          // третя оцінка: яке поле "живе" – залежить від спеціальності
    {
        int programuvannya;        // для "Комп'ютерні науки"
        int chyselni_metody;       // для "Інформатика"
        int pedagogika;            // для решти спеціальностей
    };
};

int     InputInt(const string prompt, const int min, const int max);
void    PrintMenu();
void    Create(Student* s, const int N);
void    Print(const Student* s, const int N, const int* I = nullptr);
string  SpecToStr(const Specialty spec);
Student InputKey();
int     Compare(const Student& a, const Student& b, const bool prizvDesc);
void    PhysicalSort(Student* s, const int N);
int* BuildIndexArray(const Student* s, const int N);
int     BinSearchPhysical(const Student* s, const int N, const Student& key);
int     BinSearchIndexed(const Student* s, const int* I, const int N, const Student& key);

int main()
{                             // забезпечення відображення кирилиці:
    SetConsoleCP(1251);       // встановлення сторінки win-cp1251 в потік вводу
    SetConsoleOutputCP(1251); // встановлення сторінки win-cp1251 в потік виводу

    int N = InputInt("Введіть кількість студентів N: ", 1, 1000);

    Student* s = new Student[N];  // динамічний масив структур з об'єднаннями
    int* I = nullptr;             // індексний масив (поки не побудований)
    bool created = false;         // чи введено дані
    bool sorted = false;          // чи масив фізично впорядкований

    int choice;
    do
    {
        PrintMenu();
        choice = InputInt("Ваш вибір: ", 0, 6);
        cout << endl;

        switch (choice)
        {
        case 1:
            Create(s, N);
            created = true;
            sorted = false;                 // дані змінились – порядок втрачено
            delete[] I; I = nullptr;        // індексний масив теж застарів
            break;

        case 2:
            if (!created) { cout << "Спочатку введіть дані (пункт 1)." << endl; break; }
            Print(s, N);
            break;

        case 3:
            if (!created) { cout << "Спочатку введіть дані (пункт 1)." << endl; break; }
            PhysicalSort(s, N);
            sorted = true;
            delete[] I; I = nullptr;        // елементи переставились – індекси застаріли
            cout << "Масив фізично впорядковано:" << endl;
            Print(s, N);
            break;

        case 4:
            if (!created) { cout << "Спочатку введіть дані (пункт 1)." << endl; break; }
            delete[] I;
            I = BuildIndexArray(s, N);
            cout << "Масив у індексно впорядкованому вигляді:" << endl;
            Print(s, N, I);
            break;

        case 5:
        {
            if (!created) { cout << "Спочатку введіть дані (пункт 1)." << endl; break; }
            if (!sorted) { cout << "Спочатку фізично впорядкуйте масив (пункт 3)." << endl; break; }
            Student key = InputKey();
            int pos = BinSearchPhysical(s, N, key);
            if (pos >= 0)
                cout << "Студента знайдено, його номер у масиві: " << pos + 1 << endl;
            else
                cout << "Такого студента немає." << endl;
            break;
        }

        case 6:
        {
            if (!created) { cout << "Спочатку введіть дані (пункт 1)." << endl; break; }
            if (I == nullptr) { cout << "Спочатку побудуйте індексний масив (пункт 4)." << endl; break; }
            Student key = InputKey();
            int pos = BinSearchIndexed(s, I, N, key);
            if (pos >= 0)
                cout << "Студента знайдено, його номер у масиві: " << pos + 1 << endl;
            else
                cout << "Такого студента немає." << endl;
            break;
        }
        }
        cout << endl;
    } while (choice != 0);

    delete[] I;
    delete[] s;
    return 0;
}

// Введення цілого числа з перевіркою діапазону [min; max]
int InputInt(const string prompt, const int min, const int max)
{
    int x;
    bool ok;
    do
    {
        cout << prompt;
        ok = static_cast<bool>(cin >> x);
        if (!ok)
            cin.clear();                   // скидаємо стан помилки потоку
        cin.ignore(10000, '\n');           // видаляємо залишок рядка (в т.ч. '\n')
    } while (!ok || x < min || x > max);
    return x;
}

// Виведення меню
void PrintMenu()
{
    cout << "Меню:" << endl;
    cout << " 1 - ввести дані про студентів" << endl;
    cout << " 2 - вивести таблицю" << endl;
    cout << " 3 - фізично впорядкувати масив" << endl;
    cout << " 4 - побудувати індексний масив і вивести за ним таблицю" << endl;
    cout << " 5 - бінарний пошук у фізично впорядкованому масиві" << endl;
    cout << " 6 - бінарний пошук в індексно впорядкованому масиві" << endl;
    cout << " 0 - вихід" << endl;
}

// Формування масиву: введення даних з клавіатури
void Create(Student* s, const int N)
{
    for (int i = 0; i < N; i++)
    {
        cout << "Студент № " << i + 1 << ":" << endl;

        cout << "     прізвище: "; getline(cin, s[i].prizv);
        s[i].kurs = InputInt("     курс (1-6): ", 1, 6);
        s[i].spec = (Specialty)InputInt(
            "     спеціальність (0 - комп'ютерні науки, 1 - інформатика,\n"
            "                    2 - математика та економіка,\n"
            "                    3 - фізика та інформатика, 4 - трудове навчання): ",
            0, 4);
        s[i].fizyka = InputInt("     оцінка з фізики (2-5): ", 2, 5);
        s[i].matematyka = InputInt("     оцінка з математики (2-5): ", 2, 5);

        // третя оцінка – з різних предметів залежно від спеціальності
        switch (s[i].spec)
        {
        case KOMP_NAUKY:
            s[i].programuvannya = InputInt("     оцінка з програмування (2-5): ", 2, 5);
            break;
        case INFORMATYKA:
            s[i].chyselni_metody = InputInt("     оцінка з чисельних методів (2-5): ", 2, 5);
            break;
        default:
            s[i].pedagogika = InputInt("     оцінка з педагогіки (2-5): ", 2, 5);
        }
        cout << endl;
    }
}

// Вивід масиву у вигляді таблиці.
// Якщо задано індексний масив I – рядки виводяться у порядку індексів
void Print(const Student* s, const int N, const int* I)
{
    const string line(
        "===============================================================================================================================");
    cout << line << endl;
    cout << "| №   | Прізвище        | Курс | Спеціальність           | Фізика | Математика | Програмування | Чисельні методи | Педагогіка |"
        << endl;
    cout << line << endl;

    for (int i = 0; i < N; i++)
    {
        const Student& st = (I != nullptr) ? s[I[i]] : s[i];

        cout << "| " << setw(3) << right << i + 1 << " "
            << "| " << setw(15) << left << st.prizv
            << " | " << setw(4) << right << st.kurs
            << " | " << setw(23) << left << SpecToStr(st.spec)
            << " | " << setw(6) << right << st.fizyka
            << " | " << setw(10) << right << st.matematyka;

        // з трьох останніх клітинок заповнена лише одна – залежно від спеціальності
        cout << " | " << setw(13) << right;
        if (st.spec == KOMP_NAUKY) cout << st.programuvannya; else cout << " ";

        cout << " | " << setw(15) << right;
        if (st.spec == INFORMATYKA) cout << st.chyselni_metody; else cout << " ";

        cout << " | " << setw(10) << right;
        if (st.spec != KOMP_NAUKY && st.spec != INFORMATYKA) cout << st.pedagogika; else cout << " ";

        cout << " |" << endl;
    }
    cout << line << endl;
    cout << endl;
}

// Повертає назву спеціальності
string SpecToStr(const Specialty spec)
{
    switch (spec)
    {
    case KOMP_NAUKY:      return "Комп'ютерні науки";
    case INFORMATYKA:     return "Інформатика";
    case MAT_EKONOMIKA:   return "Математика та економіка";
    case FIZ_INFORMATYKA: return "Фізика та інформатика";
    case TRUDOVE:         return "Трудове навчання";
    }
    return "";
}

// Введення ключа пошуку: прізвище, курс, оцінка з математики
Student InputKey()
{
    Student key{};
    cout << "Введіть дані для пошуку:" << endl;
    cout << "     прізвище: "; getline(cin, key.prizv);
    key.kurs = InputInt("     курс (1-6): ", 1, 6);
    key.matematyka = InputInt("     оцінка з математики (2-5): ", 2, 5);
    return key;
}

// Порівняння двох студентів за критеріями варіанта 6:
// курс -> оцінка з математики -> прізвище.
// Третя оцінка (об'єднання) у критеріях не бере участі.
// Повертає -1 (a перед b), 0 (рівні за цими критеріями), 1 (a після b).
// prizvDesc == true  – прізвища порівнюються за спаданням (фізичне впорядкування)
// prizvDesc == false – прізвища порівнюються за зростанням (індексне впорядкування)
int Compare(const Student& a, const Student& b, const bool prizvDesc)
{
    if (a.kurs != b.kurs)
        return a.kurs < b.kurs ? -1 : 1;
    if (a.matematyka != b.matematyka)
        return a.matematyka < b.matematyka ? -1 : 1;

    int c = a.prizv.compare(b.prizv);
    if (c < 0) c = -1;
    else if (c > 0) c = 1;
    return prizvDesc ? -c : c;
}

// Фізичне впорядкування масиву (метод бульбашки)
void PhysicalSort(Student* s, const int N)
{
    for (int i = 0; i < N - 1; i++)
        for (int j = 0; j < N - i - 1; j++)
            if (Compare(s[j], s[j + 1], true) > 0)
                swap(s[j], s[j + 1]);
}

// Побудова індексного масиву: масив s не змінюється, впорядковується лише I.
// Пам'ять під масив виділяється тут, звільняти її має той, хто викликає
int* BuildIndexArray(const Student* s, const int N)
{
    int* I = new int[N];
    for (int i = 0; i < N; i++)
        I[i] = i;

    for (int i = 0; i < N - 1; i++)
        for (int j = 0; j < N - i - 1; j++)
            if (Compare(s[I[j]], s[I[j + 1]], false) > 0)
                swap(I[j], I[j + 1]);
    return I;
}

// Бінарний пошук у фізично впорядкованому масиві.
// Повертає індекс знайденого студента або -1
int BinSearchPhysical(const Student* s, const int N, const Student& key)
{
    int L = 0, R = N - 1;
    while (L <= R)
    {
        int m = L + (R - L) / 2;
        int c = Compare(s[m], key, true);
        if (c == 0) return m;
        if (c < 0)  L = m + 1;
        else        R = m - 1;
    }
    return -1;
}

// Бінарний пошук в індексно впорядкованому масиві.
// Повертає справжній індекс студента в масиві s або -1
int BinSearchIndexed(const Student* s, const int* I, const int N, const Student& key)
{
    int L = 0, R = N - 1;
    while (L <= R)
    {
        int m = L + (R - L) / 2;
        int c = Compare(s[I[m]], key, false);
        if (c == 0) return I[m];
        if (c < 0)  L = m + 1;
        else        R = m - 1;
    }
    return -1;
}