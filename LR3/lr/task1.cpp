#include "task1.h"
#include <iostream>

void decimalToBinary(int n) {
    // Базовый случай: если число 0 или 1
    if (n > 1) {
        decimalToBinary(n / 2);  // Рекурсивно делим на 2
    }
    std::cout << n % 2;  // Выводим остаток от деления
}
