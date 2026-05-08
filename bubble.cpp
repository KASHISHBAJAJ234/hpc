#include <iostream>
#include <omp.h>

using namespace std;

void parallelBubbleSort(int arr[], int size)
{
    bool sorted = false;

    while(!sorted)
    {
        sorted = true;

        #pragma omp parallel for
        for(int i = 1; i < size - 1; i += 2)
        {
            if(arr[i] > arr[i + 1])
            {
                swap(arr[i], arr[i + 1]);
                sorted = false;
            }
        }

        #pragma omp parallel for
        for(int i = 0; i < size - 1; i += 2)
        {
            if(arr[i] > arr[i + 1])
            {
                swap(arr[i], arr[i + 1]);
                sorted = false;
            }
        }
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

    parallelBubbleSort(arr, size);

    cout << "\nSorted Array:\n";

    printArray(arr, size);

    return 0;
}