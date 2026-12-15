#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <iostream>
#include <iomanip>
#include <clocale>
#include <windows.h>

using namespace std;

struct date {
	int day, month, year;
};

struct product {
	char* name;
	int quant;
	double cost;
	struct date made;
	int months;
};

void title() {
	system("cls");
	cout << "          База данных «Пищевое производство»" << endl;
	cout << "------------------------------------------------------------------------------------" << endl;
}

void pathinfo() {
	char path[MAX_PATH];
	DWORD size = GetFullPathNameA("products.txt", MAX_PATH, path, NULL);
	if (size > 0 && size < MAX_PATH) {
		cout << "     Файл базы: " << path << endl;
	}
}

int menu() {
	int k = 0;
	system("cls");
	cout << endl;
	cout << "     База данных «Пищевое производство»" << endl;
	cout << endl;
	cout << "     Добавить новый элемент     ...... 1" << endl;
	cout << "     Распечатать базу товаров   ...... 2" << endl;
	cout << "     Поиск товара по названию   ...... 3" << endl;
	cout << "     Фильтр по цене  ................. 4" << endl;
	cout << "     Выход из программы  ............. 5" << endl;
	cout << "     Сортировка по количеству   ...... 6" << endl;
	cout << "     Просроченные изделия       ...... 7" << endl;
	cout << "     .................................." << endl;
	pathinfo();
	cout << "     Введите номер функции  ";
	cin >> k;

	if (cin.eof() == true) {
		return 5;
	}
	if (cin.fail() == true) {
		cin.clear();
		k = 0;
	}
	cin.ignore(10000, '\n');
	return k;
}

void back() {
	cout << endl << "Нажмите Enter для возврата в меню";
	cin.get();
}

int days(int m, int y) {
	int arr[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	if (m == 2 && (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0))) {
		return 29;
	}
	return arr[m - 1];
}

bool valid(date t) {
	if (t.year < 1 || t.year > 9999 || t.month < 1 || t.month > 12) {
		return false;
	}
	if (t.day < 1 || t.day > days(t.month, t.year)) {
		return false;
	}
	return true;
}

bool getdate(date* t) {
	cin >> t->day >> t->month >> t->year;
	if (cin.fail() == true) {
		cin.clear();
		cin.ignore(10000, '\n');
		return false;
	}
	cin.ignore(10000, '\n');
	return valid(*t);
}

product* add(product* arr, int* n) {
	char name[256];
	int quant;
	double cost;

	cout << "Название изделия: ";
	cin.getline(name, 256);
	if (cin.fail() == true) {
		cin.clear();
		cin.ignore(10000, '\n');
		cout << "Слишком длинное название" << endl;
		return arr;
	}
	if (name[0] == '\0') {
		cout << "Название не введено" << endl;
		return arr;
	}

	cout << "Количество (шт.): ";
	cin >> quant;
	if (cin.fail() == true || quant < 0) {
		cin.clear();
		cin.ignore(10000, '\n');
		cout << "Ошибка ввода количества" << endl;
		return arr;
	}
	cin.ignore(10000, '\n');

	cout << "Цена за единицу (руб.): ";
	cin >> cost;
	if (cin.fail() == true || cost < 0) {
		cin.clear();
		cin.ignore(10000, '\n');
		cout << "Ошибка ввода цены" << endl;
		return arr;
	}
	cin.ignore(10000, '\n');

	date made;
	int months;
	cout << "Дата производства (дд мм гггг): ";
	if (getdate(&made) == false) {
		cout << "Неверная дата" << endl;
		return arr;
	}
	cout << "Срок годности в месяцах: ";
	cin >> months;
	if (cin.fail() == true || months < 0 || months > 120000) {
		cin.clear();
		cin.ignore(10000, '\n');
		cout << "Неверный срок годности" << endl;
		return arr;
	}
	cin.ignore(10000, '\n');

	product* temp = (product*)realloc(arr, sizeof(product) * (*n + 1));
	if (temp == NULL) {
		cout << "Ошибка выделения памяти" << endl;
		return arr;
	}
	arr = temp;
	int i = *n;
	size_t size = strlen(name) + 1;
	arr[i].name = (char*)malloc(size);
	if (arr[i].name == NULL) {
		cout << "Ошибка выделения памяти" << endl;
		return arr;
	}
	strcpy_s(arr[i].name, size, name);
	arr[i].quant = quant;
	arr[i].cost = cost;
	arr[i].made = made;
	arr[i].months = months;
	*n = *n + 1;
	cout << "Изделие добавлено" << endl;
	return arr;
}

void head() {
	cout << left << setw(22) << "Название";
	cout << right << setw(12) << "Цена" << setw(13) << "Количество" << setw(16) << "Общая сумма";
	cout << setw(13) << "Дата" << setw(8) << "Срок" << endl;
	cout << left << setw(22) << "изделия";
	cout << right << setw(12) << "(руб.)" << setw(13) << "(шт.)" << setw(16) << "(руб.)";
	cout << setw(13) << "выпуска" << setw(8) << "(мес.)" << endl;
	cout << "------------------------------------------------------------------------------------" << endl;
}

void printone(product* p) {
	double sum = p->cost * p->quant;
	if (strlen(p->name) > 22) {
		cout << p->name << endl;
		cout << setw(22) << " ";
	}
	else {
		cout << left << setw(22) << p->name;
	}
	cout << right << setw(12) << p->cost << setw(13) << p->quant << setw(16) << sum;
	date t = p->made;
	cout << "   " << setfill('0') << setw(2) << t.day << ".";
	cout << setw(2) << t.month << "." << setw(4) << t.year;
	cout << setfill(' ') << setw(8) << p->months << endl;
}

void print(product* arr, int n) {
	double sum = 0;
	head();
	for (int i = 0; i < n; i++) {
		printone(&arr[i]);
		sum = sum + arr[i].quant * arr[i].cost;
	}
	cout << "------------------------------------------------------------------------------------" << endl;
	cout << left << setw(47) << "Всего изделий на сумму" << right << setw(16) << sum << endl;
	cout << "Количество записей в базе: " << n << endl;
}

void search(product* arr, int n) {
	char name[256];
	int k = 0;
	cout << "Введите название изделия: ";
	cin.getline(name, 256);
	if (cin.fail() == true) {
		cin.clear();
		cin.ignore(10000, '\n');
		cout << "Ошибка ввода" << endl;
		return;
	}
	head();
	for (int i = 0; i < n; i++) {
		if (strcmp(arr[i].name, name) == 0) {
			printone(&arr[i]);
			k = k + 1;
		}
	}
	cout << "Найдено изделий: " << k << endl;
}

void filter(product* arr, int n) {
	double cost;
	int k = 0;
	cout << "Введите цену (руб.): ";
	cin >> cost;
	if (cin.fail() == true || cost < 0) {
		cin.clear();
		cin.ignore(10000, '\n');
		cout << "Ошибка ввода цены" << endl;
		return;
	}
	cin.ignore(10000, '\n');
	head();
	for (int i = 0; i < n; i++) {
		if (arr[i].cost > cost) {
			printone(&arr[i]);
			k = k + 1;
		}
	}
	cout << "Найдено изделий: " << k << endl;
}

void sort(struct product* arr, int n) {
	for (int end = n - 1; end > 0; end--) {
		for (int i = 0; i < end; i++) {
			if (arr[i].quant > arr[i + 1].quant) {
				struct product temp = arr[i];
				arr[i] = arr[i + 1];
				arr[i + 1] = temp;
			}
		}
	}
}

void expired(struct product* arr, int n) {
	cout << "Сегодняшняя дата (дд мм гггг): ";
	date now;
	if (getdate(&now) == false) {
		cout << "Неверная дата" << endl;
		return;
	}
	int k = 0;
	head();
	for (int i = 0; i < n; i++) {
		struct date t = arr[i].made;
		int m = t.month - 1 + arr[i].months;
		t.year = t.year + m / 12;
		t.month = m % 12 + 1;
		if (t.day > days(t.month, t.year)) {
			t.day = days(t.month, t.year);
		}

		if (t.year < now.year || (t.year == now.year && t.month < now.month) ||
			(t.year == now.year && t.month == now.month && t.day < now.day)) {
			printone(&arr[i]);
			k = k + 1;
		}
	}
	cout << "Просрочено изделий: " << k << endl;
}

int save(struct product* arr, int n) {
	FILE* fp = NULL;
	fopen_s(&fp, "products.txt", "w");
	if (fp == NULL) {
		return 0;
	}
	fprintf(fp, "%d\n", n);
	for (int i = 0; i < n; i++) {
		struct date t = arr[i].made;
		fprintf(fp, "%s\n%d %.17g\n", arr[i].name, arr[i].quant, arr[i].cost);
		fprintf(fp, "%d %d %d\n", t.day, t.month, t.year);
		fprintf(fp, "%d\n", arr[i].months);
	}
	int error = ferror(fp);
	int closed = fclose(fp);
	if (closed != 0 || error != 0) {
		return 0;
	}
	return 1;
}

bool load(FILE* fp, product** arr, int* n) {
	int count = 0;
	int result = fscanf_s(fp, "%d", &count);
	if (result != 1 || count < 0) {
		return false;
	}
	if (count == 0) {
		return true;
	}
	*arr = (product*)calloc(count, sizeof(product));
	if (*arr == NULL) {
		return false;
	}

	for (int i = 0; i < count; i++) {
		product* p = &(*arr)[i];
		char name[256];
		result = fscanf_s(fp, " %255[^\n]", name, (unsigned)sizeof(name));
		if (result != 1) {
			return false;
		}
		result = fscanf_s(fp, "%d%lf", &p->quant, &p->cost);
		if (result != 2 || p->quant < 0 || p->cost < 0) {
			return false;
		}
		result = fscanf_s(fp, "%d%d%d", &p->made.day, &p->made.month, &p->made.year);
		if (result != 3 || valid(p->made) == false) {
			return false;
		}
		result = fscanf_s(fp, "%d", &p->months);
		if (result != 1 || p->months < 0 || p->months > 120000) {
			return false;
		}
		size_t size = strlen(name) + 1;
		p->name = (char*)malloc(size);
		if (p->name == NULL) {
			return false;
		}
		strcpy_s(p->name, size, name);
		*n = *n + 1;
	}
	return true;
}

int main() {
	setlocale(LC_ALL, "Russian");
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	cout << fixed << setprecision(2);

	product* arr = NULL;
	int n = 0;
	int k = 0;

	setlocale(LC_NUMERIC, "C");
	FILE* fp = NULL;
	int error = fopen_s(&fp, "products.txt", "r");
	if (error == 0) {
		bool ok = load(fp, &arr, &n);
		fclose(fp);
		if (ok == false) {
			cout << "Ошибка загрузки базы" << endl;
			for (int i = 0; i < n; i++) {
				free(arr[i].name);
			}
			free(arr);
			return 1;
		}
	}
	else if (error != ENOENT) {
		cout << "Не удалось открыть файл" << endl;
		return 1;
	}

	while (k != 5) {
		k = menu();
		title();

		int oldn = n;
		switch (k) {
		case 1:
			arr = add(arr, &n);
			break;
		case 2:
			print(arr, n);
			break;
		case 3:
			search(arr, n);
			break;
		case 4:
			filter(arr, n);
			break;
		case 6:
			sort(arr, n);
			cout << "Сортировка по возрастанию количества" << endl;
			print(arr, n);
			break;
		case 7:
			expired(arr, n);
			break;
		case 5:
			if (save(arr, n) == 1) {
				cout << "База сохранена" << endl;
			}
			else {
				cout << "Ошибка сохранения" << endl;
				k = 0;
			}
			break;
		default:
			cout << "Введите номер от 1 до 7" << endl;
			break;
		}

		if (n > oldn || k == 6) {
			if (save(arr, n) == 1) {
				cout << "База сохранена" << endl;
			}
			else {
				cout << "Ошибка записи. Изменения остались только в памяти." << endl;
			}
			pathinfo();
		}
		if (k != 5) {
			back();
		}
	}

	for (int i = 0; i < n; i++) {
		free(arr[i].name);
	}
	free(arr);
	return 0;
}
