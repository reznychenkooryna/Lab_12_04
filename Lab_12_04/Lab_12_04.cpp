#include "menu.h"
#include <iostream>
using namespace std;

int main() {
    string filename;

    cout << "Enter file name: ";
    cin >> filename;

    runMenu(filename);

    return 0;
}