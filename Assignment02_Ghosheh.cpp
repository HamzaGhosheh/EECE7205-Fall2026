#include <iostream>
using namespace std;

void printArray(const int arr[], int n){
    for (int i = 0; i < n; i ++){
        cout << arr[i] << " ";
    }

    cout << endl;
}

void bubbleSort(int arr[], int n, int& comparisonCount, int &switchCount){
    int iterations = 0;
    for (int i = 0; i < n - 1; i++){ // this loop symbolizes how many passes I conducted through the array
        bool swapTakesPlace = false;
        for (int j = 0; j < n - 1 - i; j++){ // this look checks for adjacent values in the array and
            comparisonCount++;
            if (arr[j] > arr[j + 1]){ // if condition is included to see if there differences with the adjacent elements and remains in bounds
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;

                switchCount++;
                swapTakesPlace = true;
            }
        }

        iterations++;

        cout << "Pass " << iterations << ": ";
        printArray(arr, n);

        if (!swapTakesPlace)
            break;
    }
}



int main() {
    // --------------------
    // int A[] = {5, 7, 14, 19, 23, 32, 34, 62};
    // int n = sizeof(A) / sizeof(A[0]);
    // int comparisonCount = 0;
    // int switches = 0;


    // cout << "Original: ";
    // printArray(A, n);
    // bubbleSort(A, n, comparisonCount, switches); 
    // cout << "Sorted: ";
    // printArray(A, n);

    // cout << "Comparisons: " << comparisonCount << endl;
    // cout << "Swaps: " << switches << endl;

    // return 0;

    // ------------------------------------

    int A[] = {5, 7, 14, 19, 23, 32, 34, 62};
    int n = sizeof(A) / sizeof(A[0]);
    int comparisonCount = 0;
    int shiftCount = 0;


    cout << "Original: " << endl;
    printArray(A, n);
    insertionSort(A, n, comparisonCount, shiftCount); 
    cout << "Sorted: ";
    printArray(A, n);

    cout << "Comparisons: " << comparisonCount << endl;
    cout << "Shifts: " << shiftCount << endl;

    return 0;
}