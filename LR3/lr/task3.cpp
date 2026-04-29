#include "task3.h"

int reverseNumber(int n, int reversed) {
    // Базовый случай: когда число стало 0
    if (n == 0) {
        return reversed;
    }

    // Добавляем последнюю цифру к reversed
    int digit = n % 10;
    return reverseNumber(n / 10, reversed * 10 + digit);
}
