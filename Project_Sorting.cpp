// Project_Sorting.cpp : This file contains the 'main' function. Program execution begins and ends there.
//For this assignment I will be using Heap Sort, Quick Sort, and Bubble Sort to see which sorting algorithm is faster by running datasets of different sizes. "clock()"  will be used to determine how long each algorithm will take and a API document will be provided to do the analysis.

#include <iostream>
#include <vector> //Used to allow dymanic array to grow or shrink size automatically
#include <fstream> //Provides file input/output streams
#include <string> //Needed for stoi()
#include <ctime> //To use clock()
#include <iomanip> //Will use for fixed and setprecision
using namespace std;

//The following is the buble sort
void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

//The next part is consisting heap sort
void heapify(vector<int>& arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left<n && arr[left]>arr[largest]) {
        largest = left;
    }
    if (right <n && arr[right]>arr[largest]) {
        largest = right;
    }
    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}
void heapSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i);
    }
    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

//Next is the quick sort
int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}
void quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

//File loader: Reads numbers from a text file and stores them into a vector<int> so sorting algorithms have the data to work.
vector<int> loadData(const string& filename) {
    vector<int> data;
    ifstream file(filename);
    int num;
    while (file >> num) {
        data.push_back(num);
    }
    file.close();
    return data;
}

//Time wrapper will measure how long each sorting took to run
//https://www.w3schools.com/cpp/ref_ctime_clock.asp used to get a better understanding to use clock_t()
double measureSortTime(vector<int> arr, void (*sortFunc)(vector<int>&)) {
    const int REPEATS = 1000; //Will repeat to get a measureable timing
    clock_t start = clock();
    for (int i = 0; i < REPEATS; i++) {
        vector<int> temp = arr; //Will copy data each time
        sortFunc(temp);
    }
    clock_t end = clock();
    double totalMicroseconds = double(end - start) * 1000000.0 / CLOCKS_PER_SEC;
    return totalMicroseconds / REPEATS; //Average time per sort in microseconds
}
//Overload for quickSort (Will need different parameters)
double measureQuickSortTime(vector<int> arr) {
    const int REPEATS = 1000; //Will repeat to get measureable timing
    clock_t start = clock();
    for (int i = 0; i < REPEATS; i++) {
        vector<int> temp = arr;
        quickSort(temp, 0, temp.size() - 1);
    }
    clock_t end = clock();
    double totalMicroseconds = double(end - start) * 1000000.0 / CLOCKS_PER_SEC;
    return totalMicroseconds / REPEATS; //Average time per sort in microseconds
}

int main() {
    //Hardcoded values for testing and screenshots
    string filename = "C:\\Users\\BALTO\\OneDrive\\Documents\\CSC382 Data Structures\\Project_Sorting\\numbers10.txt"; // Name of the text file to read from
    int algorithm = 3; // 1 = Bubble, 2 = Heap, 3 = Quick

    cout << "Using file: " << filename << endl;
    cout << "Selected algorithm: ";
    if (algorithm == 1) cout << "Bubble Sort" << endl;
    else if (algorithm == 2) cout << "Heap Sort" << endl;
    else if (algorithm == 3) cout << "Quick Sort" << endl;

    // Load data
    vector<int> data = loadData(filename);
    if (data.empty()) {
        cout << "Error: Could not read data file or file is empty\n";
        return 1;
    }

    // Will sort and output small datasets
    if (data.size() < 100) {
        if (algorithm == 1) {
            bubbleSort(data);
        }
        else if (algorithm == 2) {
            heapSort(data);
        }
        else if (algorithm == 3) {
            quickSort(data, 0, data.size() - 1);
        }

        cout << "Sorted data (" << data.size() << " numbers):\n";
        for (int num : data) {
            cout << num << " ";
        }
        cout << endl;
    }

    // Measure time for sorting
    double timeTaken = 0.0;
    if (algorithm == 1) {
        timeTaken = measureSortTime(data, bubbleSort);
    }
    else if (algorithm == 2) {
        timeTaken = measureSortTime(data, heapSort);
    }
    else if (algorithm == 3) {
        timeTaken = measureQuickSortTime(data);
    }

    cout << fixed << setprecision(4); //Will show 4 decimal places so it isn't rounded
    cout << "Average time per sort: " << timeTaken << " microseconds\n";
    return 0;
}