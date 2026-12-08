#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>
using namespace std;

    enum Specialnist { Computer_Science, Mathematics_Economics, Physics_Informatics,
                       Informatics, Labor_Training };

    struct Student
    {
        string      prizv;
        int         kurs;
        Specialnist specialnist;
        int         fizyka;
        int         matematyka;
        union
        {
            int prohramuvannia;   // для спеціальності «Комп’ютерні науки»
            int chyselni_metody;  // для спеціальності «Інформатика»
            int pedahohika;       // для всіх інших спеціальностей
        };
    };

bool ReadInt(int &x);
bool ReadDouble(double &x);
int  InputInt(const string prompt, const int min, const int max);
double InputDouble(const string prompt, const double min, const double max);
void Create(Student *p, const int N);
void Print(Student *p, const int N);
int  Utf8Extra(const string s);
double AverageMark(const Student s);
void Sort(Student *p, const int N);
int  BinSearch(Student *p, const int N, const string prizv, const int kurs, const double avg);
int *IndexSort(Student *p, const int N);
void PrintIndexSorted(Student *p, int *I, const int N);

int main()
{
    int N = InputInt("Введіть кількість студентів N: ", 1, 1000);

    Student *p = new Student[N];

    bool   created = false;   // чи введено дані
    bool   sorted  = false;   // чи масив фізично впорядкований (потрібно для бінарного пошуку)
    int    kurs;
    double avg;
    string prizv;
    int    found;
    int   *I;

    int menuItem;
    do {
        cout << endl << endl << endl;
        cout << "Виберіть дію:" << endl << endl;
        cout << " [1] - введення даних з клавіатури" << endl;
        cout << " [2] - вивід даних на екран" << endl;
        cout << " [3] - фізичне впорядкування даних" << endl;
        cout << " [4] - бінарний пошук студента за середнім балом," << endl;
        cout << "        курсом та прізвищем" << endl;
        cout << " [5] - індексне впорядкування та вивід даних"
             << endl << endl;
        cout << " [0] - вихід та завершення роботи програми" << endl << endl;
        cout << "Введіть значення: ";
        if ( !ReadInt(menuItem) )  // введено не число
            menuItem = -1;
        cout << endl << endl << endl;

        if ( menuItem >= 2 && menuItem <= 5 && !created )
        {
            cout << "Спочатку введіть дані (пункт меню [1])!" << endl;
            continue;
        }

        switch ( menuItem )
        {
        case 1:
            Create(p, N);
            created = true;
            sorted  = false;
            break;
        case 2:
            Print(p, N);
            break;
        case 3:
            Sort(p, N);
            sorted = true;
            cout << "Масив фізично впорядковано." << endl;
            break;
        case 4:
            if ( !sorted )
            {
                cout << "Бінарний пошук можна виконувати лише у впорядкованому масиві!" << endl;
                cout << "Спочатку виконайте фізичне впорядкування (пункт меню [3])." << endl;
                break;
            }
            cout << "Введіть ключі пошуку:" << endl;
            avg  = InputDouble("     середній бал: ", 1, 5);
            kurs = InputInt("     курс: ", 1, 6);

            cin.get(); // очищуємо буфер клавіатури – бо залишаються символи
            cin.sync(); // "кінець рядка", які не дають ввести наступний літерний рядок

            cout << "     прізвище: "; getline(cin, prizv);
            cout << endl;
            if ( (found = BinSearch(p, N, prizv, kurs, avg)) != -1 )
                cout << "Знайдено студента в позиції " << found+1 << endl;
            else
                cout << "Шуканого студента не знайдено" << endl;
            break;
        case 5:
            I = IndexSort(p, N);
            PrintIndexSorted(p, I, N);
            delete [] I;
            break;
        case 0:
            break;
        default:
            cout << "Ви ввели помилкове значення! "
                    "Слід ввести число - номер вибраного пункту меню" << endl;
        }
    } while ( menuItem != 0 );

    delete [] p;
    return 0;
}

bool ReadInt(int &x)
{ // читає ціле число; повертає true, якщо в рядку введено лише ціле число;
  // інакше очищує стан потоку та залишок рядка і повертає false
    cin >> x;
    if ( !cin.fail() )
    {
        while ( cin.peek() == ' ' || cin.peek() == '\t' )
            cin.get();                       // пропускаємо пробіли після числа
        if ( cin.peek() == '\n' )
            return true;                     // символ "кінець рядка" залишається в буфері
    }
    cin.clear();
    cin.ignore(10000, '\n');
    return false;
}

bool ReadDouble(double &x)
{ // читає дійсне число; повертає true, якщо в рядку введено лише число;
  // інакше очищує стан потоку та залишок рядка і повертає false
    cin >> x;
    if ( !cin.fail() )
    {
        while ( cin.peek() == ' ' || cin.peek() == '\t' )
            cin.get();
        if ( cin.peek() == '\n' )
            return true;
    }
    cin.clear();
    cin.ignore(10000, '\n');
    return false;
}

int InputInt(const string prompt, const int min, const int max)
{ // повертає введене користувачем ціле число з проміжку [min; max];
  // при помилковому введенні повторює запит
    int x;
    bool ok;
    do {
        cout << prompt;
        ok = ReadInt(x) && x >= min && x <= max;
        if ( !ok )
            cout << "     Помилка! Слід ввести ціле число від "
                 << min << " до " << max << endl;
    } while ( !ok );
    return x;
}

double InputDouble(const string prompt, const double min, const double max)
{ // повертає введене користувачем дійсне число з проміжку [min; max];
  // при помилковому введенні повторює запит
    double x;
    bool ok;
    do {
        cout << prompt;
        ok = ReadDouble(x) && x >= min && x <= max;
        if ( !ok )
            cout << "     Помилка! Слід ввести число від "
                 << min << " до " << max << " (наприклад, 4.33)" << endl;
    } while ( !ok );
    return x;
}

void Create(Student *p, const int N)
{
    for (int i=0; i<N; i++)
    {
        cout << "Студент № " << i+1 << ":" << endl;

        cin.get(); // очищуємо буфер клавіатури – бо залишаються символи
        cin.sync(); // "кінець рядка", які не дають ввести наступний літерний рядок

        do {
            cout << "     прізвище: "; getline(cin, p[i].prizv);
            if ( p[i].prizv == "" )
                cout << "     Помилка! Прізвище не може бути порожнім" << endl;
        } while ( p[i].prizv == "" );
        p[i].kurs = InputInt("     курс: ", 1, 6);
        cout << "     спеціальність (0 - Комп’ютерні науки, 1 - Математика та економіка," << endl;
        cout << "                    2 - Фізика та інформатика, 3 - Інформатика," << endl;
        p[i].specialnist = (Specialnist)InputInt(
                "                    4 - Трудове навчання): ", 0, 4);
        p[i].fizyka      = InputInt("     оцінка з фізики : ", 1, 5);
        p[i].matematyka  = InputInt("     оцінка з математики : ", 1, 5);
        switch ( p[i].specialnist )
        {
        case Computer_Science:
            p[i].prohramuvannia  = InputInt("     оцінка з програмування : ", 1, 5);
            break;
        case Informatics:
            p[i].chyselni_metody = InputInt("     оцінка з чисельних методів : ", 1, 5);
            break;
        case Mathematics_Economics:
        case Physics_Informatics:
        case Labor_Training:
            p[i].pedahohika      = InputInt("     оцінка з педагогіки : ", 1, 5);
            break;
        }
        cout << endl;
    }
}

int Utf8Extra(const string s)
{   // на macOS кирилична літера в UTF-8 займає 2 байти, а setw() рахує байти,
    // тому для вирівнювання таблиці додаємо до ширини кількість "зайвих" байтів
    int extra = 0;
    for (int i=0; i<(int)s.length(); i++)
        if ( ((unsigned char)s[i] & 0xC0) == 0x80 )
            extra++;
    return extra;
}

void Print(Student *p, const int N)
{
    // назви спеціальностей для виведення в таблицю
    string specialnistStr[] = { "Комп’ютерні науки", "Математика та економіка",
                                "Фізика та інформатика", "Інформатика",
                                "Трудове навчання" };

    cout << "============================================================================================================================"
         << endl;
    cout << "|  №  |   Прізвище   | Курс |      Спеціальність      | Фізика | Математика | Програмування | Чисельні методи | Педагогіка |"
         << endl;
    cout << "----------------------------------------------------------------------------------------------------------------------------"
         << endl;
    for (int i=0; i<N; i++)
    {
        cout << "| "    << setw(3) << right << i+1 << " ";
        cout << "| "    << setw(13 + Utf8Extra(p[i].prizv)) << left << p[i].prizv
             << "| "    << setw(4) << right << p[i].kurs << " "
             << "| "    << setw(24 + Utf8Extra(specialnistStr[ p[i].specialnist ])) << left
                        << specialnistStr[ p[i].specialnist ]
             << "| "    << setw(6) << right << p[i].fizyka << " "
             << "| "    << setw(10) << right << p[i].matematyka << " ";

        switch ( p[i].specialnist )
        {
        case Computer_Science:
            cout << "| " << setw(13) << right << p[i].prohramuvannia << " "
                 << "| " << setw(15) << right << "" << " "
                 << "| " << setw(10) << right << "" << " |" << endl;
            break;
        case Informatics:
            cout << "| " << setw(13) << right << "" << " "
                 << "| " << setw(15) << right << p[i].chyselni_metody << " "
                 << "| " << setw(10) << right << "" << " |" << endl;
            break;
        case Mathematics_Economics:
        case Physics_Informatics:
        case Labor_Training:
            cout << "| " << setw(13) << right << "" << " "
                 << "| " << setw(15) << right << "" << " "
                 << "| " << setw(10) << right << p[i].pedahohika << " |" << endl;
            break;
        }
    }
    cout << "============================================================================================================================"
         << endl;
    cout << endl;
}

double AverageMark(const Student s)
{ // повертає середній бал студента (третя оцінка залежить від спеціальності)
    int third = 0;
    switch ( s.specialnist )
    {
    case Computer_Science:
        third = s.prohramuvannia;
        break;
    case Informatics:
        third = s.chyselni_metody;
        break;
    case Mathematics_Economics:
    case Physics_Informatics:
    case Labor_Training:
        third = s.pedahohika;
        break;
    }
    return (s.fizyka + s.matematyka + third) / 3.0;
}

void Sort(Student *p, const int N)
{ // фізичне впорядкування: в першу чергу – за середнім балом,
  // в другу чергу – за курсом, в останню чергу – за прізвищем за спаданням
    Student tmp;
    for (int i0=0; i0<N-1; i0++)        // метод "бульбашки"
    for (int i1=0; i1<N-i0-1; i1++)
        if (( AverageMark(p[i1]) > AverageMark(p[i1+1]) )
            ||
            ( AverageMark(p[i1]) == AverageMark(p[i1+1]) &&
              p[i1].kurs > p[i1+1].kurs )
            ||
            ( AverageMark(p[i1]) == AverageMark(p[i1+1]) &&
              p[i1].kurs == p[i1+1].kurs &&
              p[i1].prizv < p[i1+1].prizv ))
        {
            tmp = p[i1];
            p[i1] = p[i1+1];
            p[i1+1] = tmp;
        }
}

int BinSearch(Student *p, const int N, const string prizv, const int kurs, const double avg)
{ // повертає індекс знайденого елемента або -1, якщо шуканий елемент відсутній;
  // середні бали вважаються рівними, якщо відрізняються менше ніж на 0,01
  // (користувач вводить середній бал з точністю до сотих, наприклад 4.33)
    const double eps = 0.01;
    int L=0, R=N-1, m;
    do {
        m = (L+R)/2;
        double mAvg = AverageMark(p[m]);
        if ( fabs(mAvg - avg) < eps && p[m].kurs == kurs && p[m].prizv == prizv )
            return m;
        if (( mAvg < avg - eps )
            ||
            ( fabs(mAvg - avg) < eps &&
              p[m].kurs < kurs )
            ||
            ( fabs(mAvg - avg) < eps &&
              p[m].kurs == kurs &&
              p[m].prizv > prizv ))       // прізвища впорядковані за спаданням
        {
            L = m+1;
        }
        else
        {
            R = m-1;
        }
    } while ( L <= R );
    return -1;
}

int *IndexSort(Student *p, const int N)
{ // використовуємо метод вставки для формування індексного масиву;
  // впорядкування: в першу чергу – за середнім балом, в другу чергу – за курсом,
  // в останню чергу – за прізвищем (в алфавітному порядку)
    int *I = new int[N];    // створили індексний масив

    for (int i=0; i<N; i++)
        I[i]=i;             // заповнили його початковими даними

    int i, j, value;        // починаємо сортувати масив індексів
    for (i = 1; i < N; i++)
    {
        value = I[i];
        for (j = i - 1;
             j >= 0 && (( AverageMark(p[I[j]]) > AverageMark(p[value]) ) ||
                        ( AverageMark(p[I[j]]) == AverageMark(p[value]) &&
                          p[I[j]].kurs > p[value].kurs ) ||
                        ( AverageMark(p[I[j]]) == AverageMark(p[value]) &&
                          p[I[j]].kurs == p[value].kurs &&
                          p[I[j]].prizv > p[value].prizv ));
             j--)
        {
            I[j + 1] = I[j];
        }
        I[j + 1] = value;
    }

    return I;
}

void PrintIndexSorted(Student *p, int *I, const int N)
{ // аналогічно функції Print(), але замість звертання p[i]...
  // використовуємо доступ за допомогою індексного масиву І: p[I[i]]...

    // назви спеціальностей для виведення в таблицю
    string specialnistStr[] = { "Комп’ютерні науки", "Математика та економіка",
                                "Фізика та інформатика", "Інформатика",
                                "Трудове навчання" };

    cout << "============================================================================================================================"
         << endl;
    cout << "|  №  |   Прізвище   | Курс |      Спеціальність      | Фізика | Математика | Програмування | Чисельні методи | Педагогіка |"
         << endl;
    cout << "----------------------------------------------------------------------------------------------------------------------------"
         << endl;
    for (int i=0; i<N; i++)
    {
        cout << "| "    << setw(3) << right << i+1 << " ";
        cout << "| "    << setw(13 + Utf8Extra(p[I[i]].prizv)) << left << p[I[i]].prizv
             << "| "    << setw(4) << right << p[I[i]].kurs << " "
             << "| "    << setw(24 + Utf8Extra(specialnistStr[ p[I[i]].specialnist ])) << left
                        << specialnistStr[ p[I[i]].specialnist ]
             << "| "    << setw(6) << right << p[I[i]].fizyka << " "
             << "| "    << setw(10) << right << p[I[i]].matematyka << " ";

        switch ( p[I[i]].specialnist )
        {
        case Computer_Science:
            cout << "| " << setw(13) << right << p[I[i]].prohramuvannia << " "
                 << "| " << setw(15) << right << "" << " "
                 << "| " << setw(10) << right << "" << " |" << endl;
            break;
        case Informatics:
            cout << "| " << setw(13) << right << "" << " "
                 << "| " << setw(15) << right << p[I[i]].chyselni_metody << " "
                 << "| " << setw(10) << right << "" << " |" << endl;
            break;
        case Mathematics_Economics:
        case Physics_Informatics:
        case Labor_Training:
            cout << "| " << setw(13) << right << "" << " "
                 << "| " << setw(15) << right << "" << " "
                 << "| " << setw(10) << right << p[I[i]].pedahohika << " |" << endl;
            break;
        }
    }
    cout << "============================================================================================================================"
         << endl;
    cout << endl;
}