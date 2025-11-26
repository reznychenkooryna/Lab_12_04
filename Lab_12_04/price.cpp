#include "price.h"
#include <iostream>
#include <limits>
using namespace std;

void inputRecord(Price& p) {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Product name: ";
    cin.getline(p.productName, 50);

    cout << "Shop name: ";
    cin.getline(p.shopName, 50);

    while (true) {
        cout << "Price (UAH): ";
        if (cin >> p.priceUAH && p.priceUAH >= 0) break;
        cout << "Error! Enter a positive number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void printRecord(const Price& p) {
    cout << "Product: " << p.productName
        << " | Shop: " << p.shopName
        << " | Price: " << p.priceUAH << " UAH\n";
}
