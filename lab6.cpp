#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostream>
#include <iomanip>
#include <clocale>
#include <windows.h>

using namespace std;

struct product {
	char* name;
	int quant;
	double cost;
};

void title() {
	system("cls");
	cout << "          База данных «Пищевое производство»" << endl;
	cout << "---------------------------------------------------------------" << endl;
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
	cout << "     .................................." << endl;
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
	*n = *n + 1;
	cout << "Изделие добавлено" << endl;
	return arr;
}

void head() {
	cout << left << setw(22) << "Название";
	cout << right << setw(12) << "Цена" << setw(13) << "Количество" << setw(16) << "Общая сумма" << endl;
	cout << left << setw(22) << "изделия";
	cout << right << setw(12) << "(руб.)" << setw(13) << "(шт.)" << setw(16) << "(руб.)" << endl;
	cout << "---------------------------------------------------------------" << endl;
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
	cout << right << setw(12) << p->cost << setw(13) << p->quant << setw(16) << sum << endl;
}

void print(product* arr, int n) {
	double sum = 0;
	head();
	for (int i = 0; i < n; i++) {
		printone(&arr[i]);
		sum = sum + arr[i].quant * arr[i].cost;
	}
	cout << "---------------------------------------------------------------" << endl;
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

int main() {
	setlocale(LC_ALL, "Russian");
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	cout << fixed << setprecision(2);

	product* arr = NULL;
	int n = 0;
	int k = 0;

	while (k != 5) {
		k = menu();
		title();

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
		case 5:
			cout << "Работа завершена" << endl;
			break;
		default:
			cout << "Введите номер от 1 до 6" << endl;
			break;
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
