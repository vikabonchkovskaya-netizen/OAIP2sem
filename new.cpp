#include <iostream>
#include <windows.h>
using namespace std;

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    
    int a, b;
    cout << "Привет! Это тест." << endl;
    cout << "Введи два числа: ";
    cin >> a >> b;
    cout << a << " + " << b << " = " << a + b << endl;
    
    return 0;
}