#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

template <typename T>
void swapVals(T* a, T* b) {
    T temp = *a;
    *a = *b;
    *b = temp;
}

template <typename T, typename Comparator>
void bubbleSort(T* begin, T* end, Comparator comp) {
    for (T* i = begin; i < end - 1; ++i) {
        bool swapped = false;
        for (T* j = begin; j < end - 1 - (i - begin); ++j) {
            if (comp(*(j + 1), *j)) {
                swapVals(j, j + 1);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string type;
    cin >> type;

    int N;
    cin >> N;

    if (type == "INT") {
        int* arr = new int[N];
        for (int i = 0; i < N; i++) cin >> arr[i];
        string order;
        cin >> order;
        if (order == "ASC")
            bubbleSort(arr, arr + N, [](int a, int b) { return a < b; });
        else
            bubbleSort(arr, arr + N, [](int a, int b) { return a > b; });
        for (int i = 0; i < N; i++) {
            if (i > 0) cout << " ";
            cout << arr[i];
        }
        cout << "\n";
        delete[] arr;
    } else if (type == "DOUBLE") {
        double* arr = new double[N];
        for (int i = 0; i < N; i++) cin >> arr[i];
        string order;
        cin >> order;
        if (order == "ASC")
            bubbleSort(arr, arr + N, [](double a, double b) { return a < b; });
        else
            bubbleSort(arr, arr + N, [](double a, double b) { return a > b; });
        cout << fixed << setprecision(2);
        for (int i = 0; i < N; i++) {
            if (i > 0) cout << " ";
            cout << arr[i];
        }
        cout << "\n";
        delete[] arr;
    } else if (type == "STRING") {
        string* arr = new string[N];
        for (int i = 0; i < N; i++) cin >> arr[i];
        string order;
        cin >> order;
        if (order == "ASC")
            bubbleSort(arr, arr + N, [](const string& a, const string& b) { return a < b; });
        else
            bubbleSort(arr, arr + N, [](const string& a, const string& b) { return a > b; });
        for (int i = 0; i < N; i++) {
            if (i > 0) cout << " ";
            cout << arr[i];
        }
        cout << "\n";
        delete[] arr;
    }

    return 0;
}
