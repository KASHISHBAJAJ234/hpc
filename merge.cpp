#include <iostream>
#include <omp.h>

using namespace std;

void merge(int arr[], int left, int mid, int right)
{
    int temp[right - left + 1];

    int i = left;
    int j = mid + 1;
    int k = 0;

    while(i <= mid && j <= right)
    {
        temp[k++] = (arr[i] < arr[j]) ? arr[i++] : arr[j++];
    }

    while(i <= mid)
    {
        temp[k++] = arr[i++];
    }

    while(j <= right)
    {
        temp[k++] = arr[j++];
    }

    for(int p = 0; p < k; p++)
    {
        arr[left + p] = temp[p];
    }
}

void parallelMergeSort(int arr[], int left, int right)
{
    if(left < right)
    {
        int mid = (left + right) / 2;

        #pragma omp parallel sections
        {
            #pragma omp section
            parallelMergeSort(arr, left, mid);

            #pragma omp section
            parallelMergeSort(arr, mid + 1, right);
        }

        merge(arr, left, mid, right);
    }
}

void printArray(int arr[], int size)
{
    for(int i = 0; i < size; i++)
    {
        cout << arr[i] << " ";
    }
}

int main()
{
    int size;

    cout << "Enter size: ";
    cin >> size;

    int arr[size];

    cout << "Enter elements:\n";

    for(int i = 0; i < size; i++)
    {
        cin >> arr[i];
    }

    parallelMergeSort(arr, 0, size - 1);

    cout << "\nSorted Array:\n";

    printArray(arr, size);

    return 0;
}