#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostream>
#include <clocale>
#include <windows.h>

using namespace std;

int space(char c) {
    if (c == ' ' || c == '\t' || c == '\r' || c == '\v' || c == '\f') {
        return 1;
    }
    else {
        return 0;
    }
}

void info(char* str, int* rez) {
    int word = 0;

    for (int i = 0; i < 4; i++) {
        rez[i] = 0;
    }

    for (int i = 0; str[i] != '\0'; i++) {
        rez[0] = rez[0] + 1;

        if (space(str[i]) == 1) {
            rez[3] = rez[3] + 1;
            word = 0;
        }
        else if (word == 0) {
            rez[1] = rez[1] + 1;
            word = 1;
        }

        if (str[i] >= '0' && str[i] <= '9') {
            rez[2] = rez[2] + 1;
        }
    }
}

char* input() {
    int n = 0;
    int c;

    char* str = (char*)malloc(sizeof(char));

    if (str == NULL) {
        exit(1);
    }

    c = cin.get();

    while (c != '\n' && c != EOF) {
        char* temp = (char*)realloc(str, sizeof(char) * (n + 2));

        if (temp == NULL) {
            free(str);
            exit(1);
        }

        str = temp;
        str[n] = (char)c;
        n = n + 1;

        c = cin.get();
    }

    str[n] = '\0';

    if (c == EOF && n == 0) {
        free(str);
        return NULL;
    }

    return str;
}

void printstr(char* str, int m, int h, int* line) {
    int k = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (k == m) {
            cout << endl;
            *line = *line + 1;
            k = 0;
        }

        if (k == 0 && *line % h == 0) {
            int page = *line / h + 1;
            cout << "------ Страница " << page << " ------" << endl;
        }

        if (space(str[i]) == 1) {
            cout << ' ';
        }
        else {
            cout << str[i];
        }

        k = k + 1;
    }

    cout << endl;
    *line = *line + 1;
}

int main() {
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char** text = NULL;
    int n = 0;
    int m, h;
    int line = 0;
    int rez[4];

    cout << "Анализ текста" << endl;
    cout << "------------------------" << endl;
    cout << "Введите текст, для окончания введите and:" << endl;

    while (true) {
        char* str = input();

        if (str == NULL) {
            break;
        }

        if (strcmp(str, "and") == 0) {
            free(str);
            break;
        }

        char** temp = (char**)realloc(text, sizeof(char*) * (n + 1));

        if (temp == NULL) {
            free(str);

            for (int i = 0; i < n; i++) {
                free(text[i]);
            }

            free(text);
            return 1;
        }

        text = temp;
        text[n] = str;
        n = n + 1;
    }

    cout << "Введите длину строки: ";
    cin >> m;

    cout << "Введите количество строк на странице: ";
    cin >> h;

    if (cin.fail() == true || m <= 0 || h <= 0) {
        cout << "Ошибка ввода" << endl;

        for (int i = 0; i < n; i++) {
            free(text[i]);
        }

        free(text);
        return 1;
    }

    int k = 0;

    for (int i = 0; i < n; i++) {
        info(text[i], rez);

        if (rez[2] > 0) {
            char* temp = text[i];

            for (int j = i; j > k; j--) {
                text[j] = text[j - 1];
            }

            text[k] = temp;
            k = k + 1;
        }
    }

    cout << "------------------------" << endl;

    for (int i = 0; i < n; i++) {
        info(text[i], rez);

        char s[160];

        sprintf_s(s, sizeof(s),
            " (длина: %d, слов: %d, цифр: %d, пробельных: %d)",
            rez[0], rez[1], rez[2], rez[3]);

        size_t len1 = strlen(text[i]);
        size_t len2 = strlen(s);
        size_t size = len1 + len2 + 1;

        char* temp = (char*)realloc(text[i], sizeof(char) * size);

        if (temp == NULL) {
            for (int j = i; j < n; j++) {
                free(text[j]);
            }

            free(text);
            return 1;
        }

        text[i] = temp;

        strcat_s(text[i], size, s);

        printstr(text[i], m, h, &line);

        free(text[i]);
    }

    free(text);

    return 0;
}

//
//#include <iostream>
//#include <iomanip>
//#include <stdlib.h>
//#include <clocale>
//#include <climits>
//#include <windows.h>
//
//using namespace std;
//
//int area(int i, int j, int n, int m) {
//    if (i < n / 2 && j >= m - m / 2) {
//        return 1;
//    }
//
//    if (i >= n - n / 2 && j < m / 2) {
//        return 1;
//    }
//
//    return 0;
//}
//
//int searchneg(float* arr, int n, int m, float** rez) {
//    int k = 0;
//
//    for (int i = 0; i < n; i++) {
//        for (int j = 0; j < m; j++) {
//
//            if (area(i, j, n, m) == 1) {
//
//                if (arr[i * m + j] < 0) {
//                    rez[k] = &arr[i * m + j];
//                    k = k + 1;
//                }
//            }
//        }
//    }
//
//    return k;
//}
//
//int main() {
//    setlocale(LC_ALL, "Russian");
//    SetConsoleCP(1251);
//    SetConsoleOutputCP(1251);
//
//    cout << fixed << setprecision(2);
//
//    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
//
//    int n, m;
//
//    cout << "Поиск отрицательных элементов матрицы" << endl;
//    cout << "--------------------------------------" << endl;
//
//    cout << "Введите количество строк: ";
//    cin >> n;
//
//    cout << "Введите количество столбцов: ";
//    cin >> m;
//
//    if (cin.fail() == true || n <= 0 || m <= 0) {
//        cout << "Ошибка ввода" << endl;
//        return 1;
//    }
//
//    if (n > INT_MAX / m) {
//        cout << "Слишком большой размер матрицы" << endl;
//        return 1;
//    }
//
//    float* arr = (float*)malloc(sizeof(float) * n * m);
//    float** rez = (float**)malloc(sizeof(float*) * n * m);
//
//    if (arr == NULL || rez == NULL) {
//        cout << "Ошибка выделения памяти" << endl;
//        free(arr);
//        free(rez);
//        return 1;
//    }
//
//    cout << "Введите элементы матрицы:" << endl;
//
//    for (int i = 0; i < n; i++) {
//        for (int j = 0; j < m; j++) {
//            cin >> arr[i * m + j];
//
//            if (cin.fail() == true) {
//                cout << "Ошибка ввода" << endl;
//                free(arr);
//                free(rez);
//                return 1;
//            }
//        }
//    }
//
//    cout << "--------------------------------------" << endl;
//    cout << "Исходная матрица:" << endl;
//
//    for (int i = 0; i < n; i++) {
//        for (int j = 0; j < m; j++) {
//
//            if (area(i, j, n, m) == 1) {
//                SetConsoleTextAttribute(console, 112);
//            }
//            else {
//                SetConsoleTextAttribute(console, 7);
//            }
//
//            cout << setw(8) << arr[i * m + j];
//            cout.flush();
//        }
//
//        SetConsoleTextAttribute(console, 7);
//        cout << endl;
//    }
//
//    int k = searchneg(arr, n, m, rez);
//
//    cout << "--------------------------------------" << endl;
//    cout << "Отрицательные элементы заштрихованной области:" << endl;
//
//    if (k == 0) {
//        cout << "Отрицательных элементов нет" << endl;
//    }
//    else {
//        for (int i = 0; i < k; i++) {
//            int ind = (int)(rez[i] - arr);
//            int row = ind / m;
//            int col = ind % m;
//
//            cout << "A[" << row + 1 << "][" << col + 1 << "] = ";
//            cout << *rez[i] << endl;
//        }
//    }
//
//    cout << "Количество отрицательных элементов: " << k << endl;
//
//    free(arr);
//    free(rez);
//
//    return 0;
//}
