#include "task2.h"
#include "iostream"

int ackermann(int m, int n) {
     // Защита от слишком больших значений
    if (m > 3 || (m == 3 && n > 5)) {
        std::cout << "Warning: значение может быть слишком большим!" << std::endl;
    }
     
    if (m == 0) {
        return n + 1;
    }
    else if (n == 0) {
        return ackermann(m - 1, 1);
    }
    else {
        return ackermann(m - 1, ackermann(m, n - 1));
    }
}
