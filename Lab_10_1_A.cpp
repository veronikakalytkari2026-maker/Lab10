#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

    enum Specialnist { Computer_Science, Mathematics_Economics, Physics_Informatics, Informatics };

    struct Student
    {
        string      prizv;
        int         kurs;
        Specialnist specialnist;
        int         fizyka;
        int         matematyka;
        int         informatyka;
    };

void Create(Student *p, const int N);
void Print(Student *p, const int N);
int  Utf8Extra(const string s);
void CountGood(Student *p, const int N, int &kFiz, int &kMat, int &kInf);
double PercentExcellentFizMat(Student *p, const int N);

int main()
{
    int N;
    cout << "Введіть N: "; cin >> N;

    Student *p = new Student[N];

    Create(p, N);
    Print(p, N);

    int kFiz, kMat, kInf;
    CountGood(p, N, kFiz, kMat, kInf);
    cout << "Кількість оцінок «добре» з кожного предмету:" << endl;
    cout << "     фізика      : " << kFiz << endl;
    cout << "     математика  : " << kMat << endl;
    cout << "     інформатика : " << kInf << endl;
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
        cout << "                    2 - Фізика та інформатика, 3 - Інформатика): ";
        cin >> specialnist;
        p[i].specialnist = (Specialnist)specialnist;
        cout << "     оцінка з фізики : "; cin >> p[i].fizyka;
        cout << "     оцінка з математики : "; cin >> p[i].matematyka;
        cout << "     оцінка з інформатики : "; cin >> p[i].informatyka;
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
    // символ ’ (апостроф) займає 3 байти, а на екрані – 1 позицію:
    // він уже врахований циклом вище (2 байти-продовження)
    return extra;
}

void Print(Student *p, const int N)
{
    // назви спеціальностей для виведення в таблицю
    string specialnistStr[] = { "Комп’ютерні науки", "Математика та економіка",
                                "Фізика та інформатика", "Інформатика" };

    cout << "==========================================================================================="
          << endl;
    cout << "|  №  |   Прізвище   | Курс |      Спеціальність      | Фізика | Математика | Інформатика |"
          << endl;
    cout << "-------------------------------------------------------------------------------------------"
          << endl;
    for (int i=0; i<N; i++)
    {
        cout << "| "      << setw(3) << right << i+1 << " ";
        cout << "| "      << setw(13 + Utf8Extra(p[i].prizv)) << left << p[i].prizv
              << "| "     << setw(4) << right << p[i].kurs << " "
              << "| "     << setw(24 + Utf8Extra(specialnistStr[ p[i].specialnist ])) << left
                          << specialnistStr[ p[i].specialnist ]
              << "| "     << setw(6) << right << p[i].fizyka << " "
              << "| "     << setw(10) << right << p[i].matematyka << " "
              << "| "     << setw(11) << right << p[i].informatyka << " |" << endl;
    }
    cout << "==========================================================================================="
          << endl;
    cout << endl;
}

void CountGood(Student *p, const int N, int &kFiz, int &kMat, int &kInf)
{   // обчислює кількість оцінок «добре» (4) з кожного предмету
    kFiz = 0;
    kMat = 0;
    kInf = 0;
    for (int i=0; i<N; i++)
    {
        if ( p[i].fizyka == 4 )
            kFiz++;
        if ( p[i].matematyka == 4 )
            kMat++;
        if ( p[i].informatyka == 4 )
            kInf++;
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