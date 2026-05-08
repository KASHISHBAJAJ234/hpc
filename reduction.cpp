#include <iostream>
#include <omp.h>
#include <chrono>
#include <cstdlib>

using namespace std;
using namespace chrono;

const int n = 1000;

int main()
{
    int arr[n];

    for(int i = 0; i < n; i++)
    {
        arr[i] = rand() % 1000;
    }

    int sum_s = 0, sum_p = 0;
    int min_s = arr[0], min_p = arr[0];
    int max_s = arr[0], max_p = arr[0];

    // SERIAL
    auto start1 = high_resolution_clock::now();

    for(int i = 0; i < n; i++)
    {
        sum_s += arr[i];

        if(arr[i] < min_s)
            min_s = arr[i];

        if(arr[i] > max_s)
            max_s = arr[i];
    }

    double avg_s = (double)sum_s / n;

    auto end1 = high_resolution_clock::now();

    // PARALLEL
    auto start2 = high_resolution_clock::now();

    #pragma omp parallel for reduction(+:sum_p) reduction(min:min_p) reduction(max:max_p)
    for(int i = 0; i < n; i++)
    {
        sum_p += arr[i];

        if(arr[i] < min_p)
            min_p = arr[i];

        if(arr[i] > max_p)
            max_p = arr[i];
    }

    double avg_p = (double)sum_p / n;

    auto end2 = high_resolution_clock::now();

    duration<double> serial_time = end1 - start1;
    duration<double> parallel_time = end2 - start2;

    cout << "\nSUM\n";
    cout << "Serial: " << sum_s << endl;
    cout << "Parallel: " << sum_p << endl;

    cout << "\nAVERAGE\n";
    cout << "Serial: " << avg_s << endl;
    cout << "Parallel: " << avg_p << endl;

    cout << "\nMINIMUM\n";
    cout << "Serial: " << min_s << endl;
    cout << "Parallel: " << min_p << endl;

    cout << "\nMAXIMUM\n";
    cout << "Serial: " << max_s << endl;
    cout << "Parallel: " << max_p << endl;

    cout << "\nSerial Time: " << serial_time.count() << " seconds\n";
    cout << "Parallel Time: " << parallel_time.count() << " seconds\n";

    cout << "Speedup: "
         << serial_time.count() / parallel_time.count()
         << endl;

    return 0;
}