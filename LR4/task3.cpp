#include "task3.h"
#include <iostream>
#include <sstream>
#include <vector>
#include <limits>

using namespace std;

void sort3(int &a, int &b, int &c)
{
    if (a > b)
    {
        int t = a;
        a = b;
        b = t;
    }
    if (b > c)
    {
        int t = b;
        b = c;
        c = t;
    }
    if (a > b)
    {
        int t = a;
        a = b;
        b = t;
    }
}

void calculateMedians(int *a, int n, double *b, int &bSize)
{
    bSize = 0;
    int i = 0;
    while (i < n)
    {
        if (i + 2 < n)
        {
            int x = a[i], y = a[i + 1], z = a[i + 2];
            sort3(x, y, z);
            b[bSize++] = (double)y;
            i += 3;
        }
        else
        {
            double sum = 0;
            int count = 0;
            while (i < n)
            {
                sum += a[i];
                count++;
                i++;
            }
            b[bSize++] = sum / count;
        }
    }
}

void runTask3()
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

    int *a = new int[n];
    for (int i = 0; i < n; i++)
        a[i] = temp[i];

    double *b = new double[n];
    int bSize = 0;

    cout << "Original: ";
    for (int i = 0; i < n; i++)
        cout << a[i] << " ";
    cout << endl;

    calculateMedians(a, n, b, bSize);

    cout << "Medians: ";
    for (int i = 0; i < bSize; i++)
        cout << b[i] << " ";
    cout << endl;

    delete[] a;
    delete[] b;
}