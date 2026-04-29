#include "task4.h"
#include <iostream>

void hanoi(int n, char from, char to, char aux) {
    // Базовый случай: одно кольцо
    if (n == 1) {
        std::cout << "Peremestit kolco 1 c " << from << " na " << to << std::endl;
        return;
    }

    // Перемещаем n-1 колец с from на aux
    hanoi(n - 1, from, aux, to);

    // Перемещаем самое большое кольцо с from на to
    std::cout << "Peremestit kolco  " << n << " c " << from << " na " << to << std::endl;

    // Перемещаем n-1 колец с aux на to
    hanoi(n - 1, aux, to, from);
}
