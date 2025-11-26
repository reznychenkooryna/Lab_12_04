#include "file_ops.h"
#include <fstream>
#include <iostream>
#include <cstring>
#include <limits>
using namespace std;

// Файл відкривається у режимі append, щоб не перезаписувати існуючі дані.
void addRecordsToFile(const string& filename) {
    int n;
    cout << "How many records would you like to add? ";

    // Перевірка коректності введення кількості записів
    while (!(cin >> n) || n <= 0) {
        cout << "Error! Enter a positive number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    ofstream fout(filename, ios::binary | ios::app);

    for (int i = 0; i < n; i++) {
        cout << "\nRecord #" << i + 1 << "\n";
        Price p;
        inputRecord(p);
        fout.write(reinterpret_cast<char*>(&p), sizeof(Price));
    }
}

// Всі перестановки виконуються без завантаження всіх записів у масив.
void sortFileByShopName(const string& filename) {
    fstream f(filename, ios::binary | ios::in | ios::out);

    if (!f) {
        cout << "Cannot open file.\n";
        return;
    }

    // Визначення кількості записів у файлі
    f.seekg(0, ios::end);
    long long size = f.tellg();
    int count = size / sizeof(Price);

    Price p1, p2;

    // Сортування "бульбашкою" з читанням і записом у файл
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {

            f.seekg(j * sizeof(Price));
            f.read(reinterpret_cast<char*>(&p1), sizeof(Price));

            f.seekg((j + 1) * sizeof(Price));
            f.read(reinterpret_cast<char*>(&p2), sizeof(Price));

            if (strcmp(p1.shopName, p2.shopName) > 0) {
                f.seekp(j * sizeof(Price));
                f.write(reinterpret_cast<char*>(&p2), sizeof(Price));

                f.seekp((j + 1) * sizeof(Price));
                f.write(reinterpret_cast<char*>(&p1), sizeof(Price));
            }
        }
    }

    cout << "Sorting completed.\n";
}

// Порівняння виконується через strcmp(), оскільки використовуються char[].
void searchProductInFile(const string& filename) {
    cout << "Enter product name to search: ";

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    char target[50];
    cin.getline(target, 50);

    ifstream fin(filename, ios::binary);

    if (!fin) {
        cout << "Cannot open file.\n";
        return;
    }

    Price p;
    bool found = false;

    // Перегляд усіх записів у файлі
    while (fin.read(reinterpret_cast<char*>(&p), sizeof(Price))) {
        if (strcmp(p.productName, target) == 0) {
            printRecord(p);
            found = true;
        }
    }

    if (!found) {
        cout << "Product \"" << target << "\" not found.\n";
    }
}