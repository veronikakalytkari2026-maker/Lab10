#include <iostream>
#include <iomanip>
#include <string>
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

void Create(Student *p, const int N);
void Print(Student *p, const int N);
int  Utf8Extra(const string s);
void CountGood(Student *p, const int N, int &kFiz, int &kMat,
               int &kProh, int &kChM, int &kPed);
double PercentExcellentFizMat(Student *p, const int N);

int main()
{
    int N;
    cout << "Введіть N: "; cin >> N;

    Student *p = new Student[N];

    Create(p, N);
    Print(p, N);

    int kFiz, kMat, kProh, kChM, kPed;
    CountGood(p, N, kFiz, kMat, kProh, kChM, kPed);
    cout << "Кількість оцінок «добре» з кожного предмету:" << endl;
    cout << "     фізика           : " << kFiz  << endl;
    cout << "     математика       : " << kMat  << endl;
    cout << "     програмування    : " << kProh << endl;
    cout << "     чисельні методи  : " << kChM  << endl;
    cout << "     педагогіка       : " << kPed  << endl;
    cout << endl;

    double proc = PercentExcellentFizMat(p, N);
    cout << "Процент студентів, які отримали і з фізики і з математики оцінку «5»:" << endl;
    cout << setprecision(2) << fixed << proc << "%" << endl;

    delete [] p;
    return 0;
}

void Create(Student *p, const int N)
{
    int specialnist;
    for (int i=0; i<N; i++)
    {
        cout << "Студент № " << i+1 << ":" << endl;

        cin.get(); // очищуємо буфер клавіатури – бо залишаються символи
        cin.sync(); // "кінець рядка", які не дають ввести наступний літерний рядок

        cout << "     прізвище: "; getline(cin, p[i].prizv);
        cout << "     курс: "; cin >> p[i].kurs;
        cout << "     спеціальність (0 - Комп’ютерні науки, 1 - Математика та економіка," << endl;
        cout << "                    2 - Фізика та інформатика, 3 - Інформатика," << endl;
        cout << "                    4 - Трудове навчання): ";
        cin >> specialnist;
        p[i].specialnist = (Specialnist)specialnist;
        cout << "     оцінка з фізики : "; cin >> p[i].fizyka;
        cout << "     оцінка з математики : "; cin >> p[i].matematyka;
        switch ( p[i].specialnist )
        {
        case Computer_Science:
            cout << "     оцінка з програмування : "; cin >> p[i].prohramuvannia;
            break;
        case Informatics:
            cout << "     оцінка з чисельних методів : "; cin >> p[i].chyselni_metody;
            break;
        case Mathematics_Economics:
        case Physics_Informatics:
        case Labor_Training:
            cout << "     оцінка з педагогіки : "; cin >> p[i].pedahohika;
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

void CountGood(Student *p, const int N, int &kFiz, int &kMat,
               int &kProh, int &kChM, int &kPed)
{   // обчислює кількість оцінок «добре» (4) з кожного предмету
    kFiz  = 0;
    kMat  = 0;
    kProh = 0;
    kChM  = 0;
    kPed  = 0;
    for (int i=0; i<N; i++)
    {
        if ( p[i].fizyka == 4 )
            kFiz++;
        if ( p[i].matematyka == 4 )
            kMat++;
        switch ( p[i].specialnist )
        {
        case Computer_Science:
            if ( p[i].prohramuvannia == 4 )
                kProh++;
            break;
        case Informatics:
            if ( p[i].chyselni_metody == 4 )
                kChM++;
            break;
        case Mathematics_Economics:
        case Physics_Informatics:
        case Labor_Training:
            if ( p[i].pedahohika == 4 )
                kPed++;
            break;
        }
    }
}

double PercentExcellentFizMat(Student *p, const int N)
{   // обчислює процент студентів, які отримали і з фізики і з математики оцінку «5»
    int k=0;
    for (int i=0; i<N; i++)
    {
        if ( p[i].fizyka == 5 && p[i].matematyka == 5 )
            k++;
    }
    return 100.0*k/N;
}