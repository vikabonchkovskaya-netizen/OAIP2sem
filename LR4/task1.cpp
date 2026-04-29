#include "task1.h"
#include <iostream>
#include <sstream>
#include <vector>
#include <ctime>
#include <algorithm>
#include <limits>

using namespace std;

// ========== Heap Sort ==========
void heapify(int *arr, int n, int i)
{
    int largest = i, left = 2 * i + 1, right = 2 * i + 2;
    if (left < n && arr[left] > arr[largest])
        largest = left;
    if (right < n && arr[right] > arr[largest])
        largest = right;
    if (largest != i)
    {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

void heapSort(int *arr, int n)
{
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);
    for (int i = n - 1; i > 0; i--)
    {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

// ========== Quick Sort ==========
int partition(int *arr, int low, int high)
{
    int pivot = arr[high], i = low - 1;
    for (int j = low; j < high; j++)
    {
        if (arr[j] <= pivot)
        {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(int *arr, int low, int high)
{
    if (low < high)
    {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// ========== Merge Sort ==========
void merge(int *arr, int l, int m, int r)
{
    int n1 = m - l + 1, n2 = r - m;
    int *L = new int[n1], *R = new int[n2];
    for (int i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2)
        arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    while (i < n1)
        arr[k++] = L[i++];
    while (j < n2)
        arr[k++] = R[j++];
    delete[] L;
    delete[] R;
}

void mergeSort(int *arr, int l, int r)
{
    if (l < r)
    {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

// ========== Binary Search ==========
int binSearch(int *arr, int n, int digit)
{
    int left = 0, right = n - 1;
    while (left <= right)
    {
        int mid = left + (right - left) / 2;
        if (arr[mid] == digit)
            return mid;
        if (arr[mid] < digit)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1;
}

// ========== runTask1 ==========
void runTask1()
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

    int *h = new int[n], *q = new int[n], *m = new int[n];
    for (int i = 0; i < n; i++)
    {
        h[i] = q[i] = m[i] = arr[i];
    }

    clock_t s, e;

    s = clock();
    heapSort(h, n);
    e = clock();
    double t1 = (double)(e - s) * 1000 / CLOCKS_PER_SEC;

    s = clock();
    quickSort(q, 0, n - 1);
    e = clock();
    double t2 = (double)(e - s) * 1000 / CLOCKS_PER_SEC;

    s = clock();
    mergeSort(m, 0, n - 1);
    e = clock();
    double t3 = (double)(e - s) * 1000 / CLOCKS_PER_SEC;

    cout << "Razmer: " << n << " elementov" << endl;
    cout << "Original: ";
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;

    cout << "Heap:  ";
    for (int i = 0; i < n; i++)
        cout << h[i] << " ";
    cout << "(" << t1 << " ms)" << endl;

    cout << "Quick: ";
    for (int i = 0; i < n; i++)
        cout << q[i] << " ";
    cout << "(" << t2 << " ms)" << endl;

    cout << "Merge: ";
    for (int i = 0; i < n; i++)
        cout << m[i] << " ";
    cout << "(" << t3 << " ms)" << endl;

    int search;
    cout << "Poisk chisla: ";
    cin >> search;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    int idx = binSearch(q, n, search);
    cout << "Index: " << idx << endl;

    delete[] arr;
    delete[] h;
    delete[] q;
    delete[] m;
}