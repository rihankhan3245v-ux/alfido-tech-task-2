// Online C++ compiler (editor)
// Write and run C++ online using this editor.


#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <cassert>

using namespace std;
using namespace chrono;

// 1. MERGE SORT
void mergeArrays(vector<int>& arr, int left, int mid, int right) {
    vector<int> temp;

    int i = left;
    int j = mid + 1;

    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            temp.push_back(arr[i]);
            i++;
        } else {
            temp.push_back(arr[j]);
            j++;
        }
    }

    while (i <= mid) {
        temp.push_back(arr[i]);
        i++;
    }

    while (j <= right) {
        temp.push_back(arr[j]);
        j++;
    }

    for (int k = 0; k < (int)temp.size(); k++) {
        arr[left + k] = temp[k];
    }
}

void mergeSort(vector<int>& arr, int left, int right) {
    if (left >= right) return;

    int mid = left + (right - left) / 2;

    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
    mergeArrays(arr, left, mid, right);
}

// 2. BINARY SEARCH
int binarySearch(const vector<int>& arr, int target) {
    int left = 0;
    int right = (int)arr.size() - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (arr[mid] == target)
            return mid;

        if (arr[mid] < target)
            left = mid + 1;
        else
            right = mid - 1;
    }

    return -1;
}

// 3. INTERVAL SCHEDULING
struct Interval {
    int start;
    int finish;
};

vector<Interval> intervalScheduling(vector<Interval> intervals) {
    sort(intervals.begin(), intervals.end(),
         [](const Interval& a, const Interval& b) {
             return a.finish < b.finish;
         });

    vector<Interval> selected;
    int lastFinish = -1;

    for (const auto& interval : intervals) {
        if (selected.empty() || interval.start >= lastFinish) {
            selected.push_back(interval);
            lastFinish = interval.finish;
        }
    }

    return selected;
}

// TESTING
void runTests() {
    vector<int> arr = {5, 2, 9, 1, 5, 6};
    mergeSort(arr, 0, (int)arr.size() - 1);

    vector<int> expected = {1, 2, 5, 5, 6, 9};
    assert(arr == expected);

    vector<int> sorted = {2, 5, 8, 12, 16, 23, 27};
    assert(binarySearch(sorted, 16) == 4);
    assert(binarySearch(sorted, 100) == -1);

    vector<Interval> jobs = {
        {1, 3}, {2, 5}, {4, 7}, {1, 8}, {8, 9}
    };

    vector<Interval> result = intervalScheduling(jobs);
    assert(result.size() == 3);

    cout << "All test cases passed!" << endl;
}

// RUNTIME TESTING
void benchmark() {
    cout << "\nRUNTIME ANALYSIS\n";

    cout << left << setw(15) << "Input Size"
         << setw(20) << "Merge Sort (ms)"
         << setw(25) << "Binary Search (ms)"
         << "Interval Scheduling (ms)" << endl;

    vector<int> sizes = {1000, 5000, 10000, 50000};

    for (int n : sizes) {
        vector<int> arr(n);

        for (int i = 0; i < n; i++) {
            arr[i] = n - i;
        }

        auto start = high_resolution_clock::now();
        mergeSort(arr, 0, n - 1);
        auto stop = high_resolution_clock::now();

        double mergeTime =
            duration<double, milli>(stop - start).count();

        start = high_resolution_clock::now();

        for (int i = 0; i < 100000; i++) {
            binarySearch(arr, n / 2);
        }

        stop = high_resolution_clock::now();

        double searchTime =
            duration<double, milli>(stop - start).count();

        vector<Interval> intervals;

        for (int i = 0; i < n; i++) {
            intervals.push_back({i, i + 2});
        }

        start = high_resolution_clock::now();
        intervalScheduling(intervals);
        stop = high_resolution_clock::now();

        double intervalTime =
            duration<double, milli>(stop - start).count();

        cout << left << setw(15) << n
             << setw(20) << fixed << setprecision(3) << mergeTime
             << setw(25) << searchTime
             << intervalTime << endl;
    }
}

// MAIN FUNCTION
int main() {
    cout << "====================================\n";
    cout << " ALFIDO TECH INTERNSHIP TASK 2\n";
    cout << " Algorithms & Problem Solving\n";
    cout << "====================================\n\n";

    runTests();
cout << "\nEXTRA MERGE SORT TEST\n";
cout << "\nEXTRA BINARY SEARCH TEST\n";

vector<int> a = {2, 4, 6, 8, 10};

cout << binarySearch(a, 6) << endl;
cout << binarySearch(a, 7) << endl;
vector<int> test = {9, 4, 1, 7, 3};

mergeSort(test, 0, test.size() - 1);

for (int x : test)
    cout << x << " ";

cout << endl;
    vector<int> numbers = {38, 12, 27, 5, 19, 42, 7};

    cout << "\nMERGE SORT\n";
    cout << "Before sorting: ";

    for (int x : numbers)
        cout << x << " ";

    mergeSort(numbers, 0, (int)numbers.size() - 1);

    cout << "\nAfter sorting: ";

    for (int x : numbers)
        cout << x << " ";

    cout << "\n\nBINARY SEARCH\n";
cout << "\nEXTRA INTERVAL TEST\n";

vector<Interval> jobs = {
    {1, 2}, {2, 3}, {3, 4}, {1, 5}
};

vector<Interval> answer = intervalScheduling(jobs);

cout << "Selected: " << answer.size() << endl;
    for (const auto& x : answer) {
    cout << "[" << x.start << ", " << x.finish << ")\n";
}
    int target = 27;
    int position = binarySearch(numbers, target);

    if (position != -1)
        cout << "Element " << target
             << " found at index " << position << endl;
    else
        cout << "Element not found" << endl;

    cout << "\nINTERVAL SCHEDULING\n";

    vector<Interval> intervals = {
        {1, 3}, {2, 5}, {4, 7}, {1, 8}, {8, 9}
    };

    vector<Interval> selected = intervalScheduling(intervals);

    cout << "Selected intervals:\n";

    for (const auto& interval : selected) {
        cout << "[" << interval.start
             << ", " << interval.finish << ")\n";
    }

    cout << "Total selected: " << selected.size() << endl;

    benchmark();

    cout << "\nProgram completed successfully!\n";

    return 0;
}
