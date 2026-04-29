#include "task2.h"
#include <iostream>
#include <sstream>
#include <vector>
#include <limits>

using namespace std;

void printArray(int *arr, int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
}

void logStep(int *arr, int n, char *log, int &logPos)
{
    for (int i = 0; i < n; i++)
    {
        int val = arr[i];
        if (val == 0)
        {
            log[logPos++] = '0';
            log[logPos++] = ' ';
        }
        else
        {
            if (val < 0)
            {
                log[logPos++] = '-';
                val = -val;
            }
            char temp[20];
            int tIdx = 0;
            while (val > 0)
            {
                temp[tIdx++] = (val % 10) + '0';
                val /= 10;
            }
            for (int k = tIdx - 1; k >= 0; --k)
            {
                log[logPos++] = temp[k];
            }
            log[logPos++] = ' ';
        }
    }
    log[logPos++] = '\n';
    log[logPos] = '\0';
}

void interpolationSort(int *arr, int n, char *log, int &logPos)
{
    logStep(arr, n, log, logPos);

    for (int i = 0; i < n; i++)
    {
        int key = arr[i];
        int pos = i;

        while (pos > 0 && arr[pos - 1] > key)
        {
            arr[pos] = arr[pos - 1];
            pos--;
        }
        arr[pos] = key;

        logStep(arr, n, log, logPos);
    }
}

long long binpow(int digit, int powder, int mod)
{
    long long res = 1;
    long long base = digit % mod;
    while (powder > 0)
    {
        if (powder % 2 == 1)
            res = (res * base) % mod;
        base = (base * base) % mod;
        powder /= 2;
    }
    return res;
}

void runTask2()
{
    string line;
    vector<int> temp;
    int num;

    cout << "Vvedite chisla cherez probel: ";

    getline(cin, line);
    stringstream ss(line);

    while (ss >> num)
    {
        temp.push_back(num);
    }

    int n = temp.size();
    if (n == 0)
    {
        cout << "Oshibka: pustoy massiv!" << endl;
        return;
    }

    int *arr = new int[n];
    for (int i = 0; i < n; i++)
        arr[i] = temp[i];

    char *log = new char[100000];
    int logPos = 0;
    log[0] = '\0';

    cout << "Original: ";
    printArray(arr, n);
    cout << endl;

    interpolationSort(arr, n, log, logPos);

    cout << log;

    cout << "Result: ";
    printArray(arr, n);
    cout << endl;

    int base, power, mod;
    cout << "Vvedite base, power, mod: ";
    cin >> base >> power >> mod;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    long long res = binpow(base, power, mod);
    cout << "binpow = " << res << endl;
    cout << endl;

    int search;
    cout << "Vvedite chislo dlya poiska: ";
    cin >> search;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    int idx = binSearch(arr, n, search);
    cout << "Index: " << idx << endl;

    if (idx != -1)
    {
        long long idxPow = binpow(idx, n, mod);
        cout << "Index " << idx << " ^ " << n << " mod " << mod << " = " << idxPow << endl;
    }
    else
    {
        cout << "Chislo ne naydeno!" << endl;
    }

    delete[] arr;
    delete[] log;
}