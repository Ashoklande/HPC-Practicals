#include <iostream>
#include <stdlib.h>
#include <omp.h>

using namespace std;

// Function to merge two sorted halves
void merge(int a[], int i1, int j1, int i2, int j2) {
    int temp[1000]; // Temporary array for merging
    int i = i1, j = i2, k = 0;

    while (i <= j1 && j <= j2) {
        if (a[i] < a[j])
            temp[k++] = a[i++];
        else
            temp[k++] = a[j++];
    }

    while (i <= j1) temp[k++] = a[i++];
    while (j <= j2) temp[k++] = a[j++];

    for (i = i1, j = 0; i <= j2; i++, j++)
        a[i] = temp[j];
}

// Function to perform merge sort
void mergesort(int a[], int i, int j) {
    int mid;
    if (i < j) {
        mid = (i + j) / 2;

        // Parallel sections for recursive calls
        #pragma omp parallel sections
        {
            #pragma omp section
            {
                mergesort(a, i, mid);
            }
            #pragma omp section
            {
                mergesort(a, mid + 1, j);
            }
        }
        merge(a, i, mid, mid + 1, j);
    }
}

int main() {
    int n;
    cout << "Enter total no of elements: ";
    cin >> n;

    int arr[n];
    cout << "Enter elements: ";
    for (int i = 0; i < n; i++) cin >> arr[i];

    // Display original array
    std::cout << "Given array is: ";
    for (int i = 0; i < n; i++) std::cout << arr[i] << " ";
    std::cout << std::endl;

    double start = omp_get_wtime();

    // Start Parallel Merge Sort
    mergesort(arr, 0, n - 1);

    double stop = omp_get_wtime();

    // Display sorted array
    std::cout << "Sorted array is: ";
    for (int i = 0; i < n; i++) std::cout << arr[i] << " ";
    std::cout << std::endl;

    std::cout << "Time taken: " << stop - start << " seconds" << std::endl;

    return 0;
}

