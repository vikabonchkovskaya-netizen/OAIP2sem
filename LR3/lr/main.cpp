#include <iostream>
#include "task1.h"
#include "task2.h"
#include "task3.h"
#include "task4.h"

int main() {
    int choice;
    
    do {
        std::cout << "Vyberite zadanie (0-4): ";
        std::cin >> choice;
        
        switch(choice) {
            case 0: {
                break;
            }
            
            case 1: {
                // Zadanie 1: Desyatichnoe v dvoichnoe
                int num;
                std::cout << "Vvedite desyatichnoe chislo: ";
                std::cin >> num;
                std::cout << "Dvoichnoe predstavlenie: ";
                decimalToBinary(num);
                std::cout << std::endl;
                break;
            }
            
            case 2: {
                // Zadanie 2: Funktsiya Akkermanna
                int m, n;
                std::cout << "Vvedite m: ";
                std::cin >> m;
                std::cout << "Vvedite n: ";
                std::cin >> n;
                std::cout << "A(" << m << ", " << n << ") = " << ackermann(m, n) << std::endl;
                break;
            }
            
            case 3: {
                // Zadanie 3: Razvorot chisla
                int num;
                std::cout << "Vvedite chislo: ";
                std::cin >> num;
                std::cout << "Razvernutoe chislo: " << reverseNumber(num) << std::endl;
                break;
            }
            
            case 4: {
                // Zadanie 4: Khanoyskaya bashnya
                int n;
                std::cout << "Vvedite kolichestvo kolets: ";
                std::cin >> n;
                std::cout << "\nShagi peremeshcheniya:\n";
                hanoi(n, 'A', 'C', 'B');
                break;
            }
            
            default:
                std::cout << "Neverny vybor! Vvedite 0-4.\n";
        }
        
    } while (choice != 0);
    
    return 0;
}