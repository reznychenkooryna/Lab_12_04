#include "menu.h"
#include "file_ops.h"
#include <iostream>
using namespace std;

// Меню циклічне й завершується лише при виборі Exit.
void runMenu(const string& filename) {
    while (true) {
        cout << "\n----- MENU -----\n"
            << "1. Add records to file\n"
            << "2. Sort records by shop name\n"
            << "3. Search for a product\n"
            << "4. Exit\n"
            << "Your choice: ";

        int choice;
        cin >> choice;

        switch (choice) {
        case 1: addRecordsToFile(filename); break;
        case 2: sortFileByShopName(filename); break;
        case 3: searchProductInFile(filename); break;
        case 4: return;                     // вихід з меню
        default:
            cout << "Invalid choice!\n";
        }
    }
}
