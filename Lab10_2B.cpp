#include <iostream>
#include <iomanip>
#include <string>
#include <Windows.h>

using namespace std;

// Перелік спеціальностей
enum Spec { KN, INF, ME, FI, TN };
string specStr[] = {
    "Комп'ютерні науки",
    "Інформатика",
    "Математика та економіка",
    "Фізика та інформатика",
    "Трудове навчання"
};

// Структура студента для Рівня В з анонімним об'єднанням
struct Student {
    string prizv;
    unsigned kurs;
    Spec spec;
    int fizyka;
    int matematyka;
    union {
        int programuvannya;  // третя оцінка для "Комп'ютерні науки"
        int chyselni_metody; // третя оцінка для "Інформатика"
        int pedagogika;      // третя оцінка для "Математика та економіка", "Фізика та інформатика", "Трудове навчання"
    };
};

// Прототипи функцій
int InputInt(const string prompt, int minVal, int maxVal);
void Create(Student* s, const int N);
void Print(Student* s, const int N);
void Sort(Student* s, const int N);
int* IndexSort(Student* s, const int N);
void PrintIndexSorted(Student* s, int* I, const int N);
int BinSearch(Student* s, const int N, const string prizv, const unsigned kurs, const Spec spec);

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int N;
    Student* s;
    int menuItem;
    int* I;
    unsigned kurs;
    int ispec;
    Spec spec;
    string prizv;
    int found;

    N = InputInt("Введіть кількість студентів: ", 1, 100);
    s = new Student[N];

    do {
        cout << "\n================ МЕНЮ (Рівень В) ================\n";
        cout << " [1] - введення даних з клавіатури\n";
        cout << " [2] - вивід даних на екран\n";
        cout << " [3] - фізичне впорядкування даних\n";
        cout << " [4] - індексне впорядкування та вивід\n";
        cout << " [5] - бінарний пошук студента\n";
        cout << " [0] - вихід\n";
        cout << "===================================================\n";
        menuItem = InputInt("Виберіть дію: ", 0, 5);
        cout << endl;

        switch (menuItem) {
        case 1:
            Create(s, N);
            break;
        case 2:
            Print(s, N);
            break;
        case 3:
            Sort(s, N);
            cout << "Масив фізично впорядковано!\n";
            break;
        case 4:
            I = IndexSort(s, N);
            PrintIndexSorted(s, I, N);
            delete[] I; // звільняємо пам'ять індексного масиву
            break;
        case 5:
            cout << "УВАГА! Перед бінарним пошуком масив має бути фізично впорядкованим (пункт 3)!\n";
            kurs = InputInt("Введіть курс (1-6): ", 1, 6);
            ispec = InputInt("Спеціальність (0 - КН, 1 - ІНФ, 2 - МЕ, 3 - ФІ, 4 - ТН): ", 0, 4);
            spec = (Spec)ispec;

            cin.ignore();
            cout << "Введіть прізвище: ";
            getline(cin, prizv);

            found = BinSearch(s, N, prizv, kurs, spec);
            if (found != -1)
                cout << "Студента знайдено на позиції № " << found + 1 << endl;
            else
                cout << "Шуканого студента не знайдено.\n";
            break;
        case 0:
            break;
        }
    } while (menuItem != 0);

    delete[] s;
    return 0;
}

// Безпечне введення цілого числа у заданих межах
int InputInt(const string prompt, int minVal, int maxVal) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= minVal && val <= maxVal) {
            return val;
        }
        cout << "Помилка! Введіть ціле число від " << minVal << " до " << maxVal << ".\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

// Заповнення масиву структур студентами
void Create(Student* s, const int N) {
    int i;
    int ispec;

    for (i = 0; i < N; i++) {
        cout << "Студент № " << i + 1 << ":\n";
        cin.ignore();
        cout << " Прізвище: ";
        getline(cin, s[i].prizv);
        s[i].kurs = InputInt(" Курс (1-6): ", 1, 6);
        ispec = InputInt(" Спеціальність (0 - КН, 1 - ІНФ, 2 - МЕ, 3 - ФІ, 4 - ТН): ", 0, 4);
        s[i].spec = (Spec)ispec;
        s[i].fizyka = InputInt(" Оцінка з фізики (2-5): ", 2, 5);
        s[i].matematyka = InputInt(" Оцінка з математики (2-5): ", 2, 5);

        // Залежно від спеціальності записуємо третю оцінку у відповідне поле об'єднання
        switch (s[i].spec) {
        case KN:
            s[i].programuvannya = InputInt(" Оцінка з програмування (2-5): ", 2, 5);
            break;
        case INF:
            s[i].chyselni_metody = InputInt(" Оцінка з чисельних методів (2-5): ", 2, 5);
            break;
        default:
            s[i].pedagogika = InputInt(" Оцінка з педагогіки (2-5): ", 2, 5);
            break;
        }
        cout << endl;
    }
}

// Вивід масиву у вигляді таблиці з 9 клітинок на рядок
void Print(Student* s, const int N) {
    int i;

    cout << "====================================================================================================\n";
    cout << "| № |   Прізвище   | Курс |      Спеціальність      | Фізика | Матем. | Прогр. | Чис.мет. | Педаг. |\n";
    cout << "----------------------------------------------------------------------------------------------------\n";
    for (i = 0; i < N; i++) {
        cout << "| " << setw(1) << right << i + 1 << " "
            << "| " << setw(12) << left << s[i].prizv << " "
            << "| " << setw(4) << right << s[i].kurs << " "
            << "| " << setw(23) << left << specStr[s[i].spec] << " "
            << "| " << setw(6) << right << s[i].fizyka << " "
            << "| " << setw(6) << right << s[i].matematyka << " ";

        // Виводимо лише одну клітинку з трьох третіх оцінок
        switch (s[i].spec) {
        case KN:
            cout << "| " << setw(6) << right << s[i].programuvannya << " |        |        |\n";
            break;
        case INF:
            cout << "|        | " << setw(8) << right << s[i].chyselni_metody << " |        |\n";
            break;
        default:
            cout << "|        |          | " << setw(6) << right << s[i].pedagogika << " |\n";
            break;
        }
    }
    cout << "====================================================================================================\n\n";
}

// Фізичне впорядкування: курс (зростання) -> спеціальність (зростання) -> прізвище (спадання)
void Sort(Student* s, const int N) {
    Student tmp;
    int i0;
    int i1;

    for (i0 = 0; i0 < N - 1; i0++) {
        for (i1 = 0; i1 < N - i0 - 1; i1++) {
            if ((s[i1].kurs > s[i1 + 1].kurs) ||
                (s[i1].kurs == s[i1 + 1].kurs && specStr[s[i1].spec] > specStr[s[i1 + 1].spec]) ||
                (s[i1].kurs == s[i1 + 1].kurs && specStr[s[i1].spec] == specStr[s[i1 + 1].spec] && s[i1].prizv < s[i1 + 1].prizv))
            {
                tmp = s[i1];
                s[i1] = s[i1 + 1];
                s[i1 + 1] = tmp;
            }
        }
    }
}

// Індексне впорядкування (метод вставки): формує масив індексів без зміни масиву s
int* IndexSort(Student* s, const int N) {
    int* I;
    int i;
    int j;
    int value;

    I = new int[N];
    for (i = 0; i < N; i++)
        I[i] = i;

    for (i = 1; i < N; i++) {
        value = I[i];
        for (j = i - 1; j >= 0 && (
            (s[I[j]].kurs > s[value].kurs) ||
            (s[I[j]].kurs == s[value].kurs && specStr[s[I[j]].spec] > specStr[s[value].spec]) ||
            (s[I[j]].kurs == s[value].kurs && specStr[s[I[j]].spec] == specStr[s[value].spec] && s[I[j]].prizv < s[value].prizv)
            ); j--)
        {
            I[j + 1] = I[j];
        }
        I[j + 1] = value;
    }
    return I;
}

// Вивід елементів основного масиву у порядку, заданому індексним масивом I
void PrintIndexSorted(Student* s, int* I, const int N) {
    int i;

    cout << "====================================================================================================\n";
    cout << "| № |   Прізвище   | Курс |      Спеціальність      | Фізика | Матем. | Прогр. | Чис.мет. | Педаг. |\n";
    cout << "----------------------------------------------------------------------------------------------------\n";
    for (i = 0; i < N; i++) {
        cout << "| " << setw(1) << right << i + 1 << " "
            << "| " << setw(12) << left << s[I[i]].prizv << " "
            << "| " << setw(4) << right << s[I[i]].kurs << " "
            << "| " << setw(23) << left << specStr[s[I[i]].spec] << " "
            << "| " << setw(6) << right << s[I[i]].fizyka << " "
            << "| " << setw(6) << right << s[I[i]].matematyka << " ";

        switch (s[I[i]].spec) {
        case KN:
            cout << "| " << setw(6) << right << s[I[i]].programuvannya << " |        |        |\n";
            break;
        case INF:
            cout << "|        | " << setw(8) << right << s[I[i]].chyselni_metody << " |        |\n";
            break;
        default:
            cout << "|        |          | " << setw(6) << right << s[I[i]].pedagogika << " |\n";
            break;
        }
    }
    cout << "====================================================================================================\n\n";
}

// Бінарний пошук студента за прізвищем, курсом та спеціальністю у фізично впорядкованому масиві
int BinSearch(Student* s, const int N, const string prizv, const unsigned kurs, const Spec spec) {
    int L;
    int R;
    int m;

    L = 0;
    R = N - 1;
    do {
        m = (L + R) / 2;
        if (s[m].prizv == prizv && s[m].kurs == kurs && s[m].spec == spec)
            return m;

        if ((s[m].kurs < kurs) ||
            (s[m].kurs == kurs && specStr[s[m].spec] < specStr[spec]) ||
            (s[m].kurs == kurs && specStr[s[m].spec] == specStr[spec] && s[m].prizv > prizv))
        {
            L = m + 1;
        }
        else {
            R = m - 1;
        }
    } while (L <= R);
    return -1;
}