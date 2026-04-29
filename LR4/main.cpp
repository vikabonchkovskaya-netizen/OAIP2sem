#include <iostream>
#include <limits>
#include <string>
#include <sstream>
#include <vector>
#include "task1.h"
#include "task2.h"
#include "task3.h"

using namespace std;

// Объявления функций
void runTask1();
void runTask2();
void runTask3();

void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void showMenu()
{
    cout << "1. Zadanie 1 - Sortirovki" << endl;
    cout << "2. Zadanie 2 - Interpolyatsionnaya" << endl;
    cout << "3. Zadanie 3 - Mediany" << endl;
    cout << "4. Zadanie 4 - Info o Vector" << endl;
    cout << "0. Vykhod" << endl;
    cout << "Vyberite: ";
}

int main()
{
    int choice;

    while (true)
    {
        showMenu();

        if (!(cin >> choice))
        {
            clearInput();
            cout << "Oshibka vvoda!" << endl;
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
        {
        case 1:
            runTask1();
            cout << "Nazhmite Enter...";
            cin.get();
            break;
        case 2:
            runTask2();
            cout << "Nazhmite Enter...";
            cin.get();
            break;
        case 3:
            runTask3();
            cout << "Nazhmite Enter...";
            cin.get();
            break;
        case 4:
            cout << "Biblioteka Vector v task4.h" << endl;
            cout << "Nazhmite Enter...";
            cin.get();
            break;
        case 0:
            return 0;
        default:
            cout << "Nevernyy vybor!" << endl;
            cout << "Nazhmite Enter...";
            cin.get();
            break;
        }
    }

    return 0;
}