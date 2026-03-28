
/*
Name: Byron Cholo
Date : 3/27/2026
Description : Empirical analysis of Quick Sort

This program:
1. Generates random vectors of increasing sizes
2. Sorts them using Quick Sort
3. Measures execution time
4. Saves results into a CSV file for Excel
*/

#include <iostream>
#include <vector>
#include <fstream>
#include <chrono>
#include <random>
#include <iomanip>

using namespace std;
using namespace std::chrono;

// swap function
void swap1(vector<int>& A, int i, int j) {
    int temp = A[i];
    A[i] = A[j];
    A[j] = temp;
}

// Hoare partition
int hoarePartition(vector<int>& A, int left, int right) {
    int pivot = A[left];
    int i = left;
    int j = right + 1;

    while (true) {
        do {
            i++;
        } while (i <= right && A[i] < pivot);

        do {
            j--;
        } while (A[j] > pivot);

        if (i >= j) {
            break;
        }

        swap1(A, i, j);
    }

    swap1(A, left, j);
    return j;
}

// Quick Sort
void quickSort(vector<int>& A, int start, int end) {
    if (start < end) {
        int pivot = hoarePartition(A, start, end);
        quickSort(A, start, pivot - 1);
        quickSort(A, pivot + 1, end);
    }
}

// generate a random vector of size n
vector<int> generateRandomVector(int n, int minValue = 1, int maxValue = 1000000) {
    vector<int> A(n);

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(minValue, maxValue);

    for (int i = 0; i < n; i++) {
        A[i] = dist(gen);
    }

    return A;
}

int main() {
    ofstream file("quicksort_results.csv");

    if (!file.is_open()) {
        cout << "Error opening file." << endl;
        return 1;
    }

    // CSV header
    file << "InputSize,TimeMicroseconds,TimeMilliseconds\n";

    cout << "Running Quick Sort..." << endl;


    for (int n = 1000; n <= 50000; n += 1000) {
        vector<int> A = generateRandomVector(n);

        auto start = high_resolution_clock::now();

        quickSort(A, 0, (int)A.size() - 1);

        auto end = high_resolution_clock::now();

        auto durationMicro = duration_cast<microseconds>(end - start).count();
        double durationMilli = durationMicro / 1000.0;

        file << n << "," << durationMicro << "," << fixed << setprecision(3) << durationMilli << "\n";

        cout << "n = " << n
             << " -> " << durationMicro << " microseconds"
             << " (" << durationMilli << " ms)" << endl;
    }

    file.close();

    cout << "\nResults saved in quicksort_results.csv" << endl;
    cout << "Open this file in Excel to make the graph." << endl;

    return 0;
}