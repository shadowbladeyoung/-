#include <vector>
#include <algorithm>
#include <chrono>
#include <random>
#include <fstream>
#include <set>
#include <string>
#include <cstdlib>
#include <forward_list>
using namespace std;

void generateRandomData(vector<int>& arr, mt19937& rng) {
    uniform_int_distribution<int> dist(0, 1000000000);

    for (int& x : arr) {
        x = dist(rng);
    }
}

void quickSort(vector<int>& a, int left, int right) {
    if (left >= right) return;

    int pivot = a[right], i = left;

    for (int j = left; j < right; ++j) {
        if (a[j] <= pivot) {
            swap(a[i], a[j]);
            i++;
        }
    }

    swap(a[i], a[right]);

    quickSort(a, left, i - 1);
    quickSort(a, i + 1, right);
}

void mergeSort(vector<int>& a, vector<int>& temp,
    int left, int right) {
    if (left >= right) return;

    int mid = left + (right - left) / 2;

    mergeSort(a, temp, left, mid);
    mergeSort(a, temp, mid + 1, right);

    int i = left, j = mid + 1, k = left;

    while (i <= mid && j <= right) {
        if (a[i] <= a[j])
            temp[k++] = a[i++];
        else
            temp[k++] = a[j++];
    }

    while (i <= mid)
        temp[k++] = a[i++];

    while (j <= right)
        temp[k++] = a[j++];

    for (int p = left; p <= right; ++p)
        a[p] = temp[p];
}

int compareInts(const void* lhs, const void* rhs) {
    int a = *static_cast<const int*>(lhs);
    int b = *static_cast<const int*>(rhs);

    return (a > b) - (a < b);
}

int main() {
    vector<int> sizes = {
        10, 20, 50, 100, 200,
        500, 1000, 2000, 5000, 10000
    };

    const int trials = 500;

    mt19937 rng(20261213);

    ofstream csv("results.csv");

    csv << "n;quick_sort;merge_sort;standart_sort;qsort;list_sort\n";

    for (int n : sizes) {
        set<vector<int>> seen;

        vector<int> quick(n);
        vector<int> merge(n);
        vector<int> standart(n);
        vector<int> qsorted(n);
        vector<int> temp(n);
        forward_list<int> linked;

        double quickTotal = 0;
        double mergeTotal = 0;
        double standartTotal = 0;
        double qsortTotal = 0;
        double listTotal = 0;

        for (int t = 0; t < trials; ++t) {

            do {
                generateRandomData(quick, rng);
            } while (!seen.insert(quick).second);

            copy(quick.begin(), quick.end(), merge.begin());
            copy(quick.begin(), quick.end(), standart.begin());
            copy(quick.begin(), quick.end(), qsorted.begin());
            linked.assign(quick.begin(), quick.end());

            auto start = chrono::steady_clock::now();

            quickSort(quick, 0, n - 1);

            auto finish = chrono::steady_clock::now();

            quickTotal += chrono::duration<double, milli>(finish - start).count();

            start = chrono::steady_clock::now();

            mergeSort(merge, temp, 0, n - 1);

            finish = chrono::steady_clock::now();

            mergeTotal += chrono::duration<double, milli>(finish - start).count();

            start = chrono::steady_clock::now();

            sort(standart.begin(), standart.end());

            finish = chrono::steady_clock::now();

            standartTotal += chrono::duration<double, milli>(finish - start).count();

            start = chrono::steady_clock::now();

            qsort(qsorted.data(), qsorted.size(), sizeof(int), compareInts);

            finish = chrono::steady_clock::now();

            qsortTotal += chrono::duration<double, milli>(finish - start).count();

            start = chrono::steady_clock::now();

            linked.sort();

            finish = chrono::steady_clock::now();

            listTotal += chrono::duration<double, milli>(finish - start).count();

            if (quick != merge || quick != standart || quick != qsorted ||
                !is_sorted(quick.begin(), quick.end()) ||
                !equal(linked.begin(), linked.end(),
                    standart.begin(), standart.end()))
                return 2;
        }

        csv << n << ";";
        string s = to_string(quickTotal / trials);
        replace(s.begin(), s.end(), '.', ',');
        csv << s << ";";
        s = to_string(mergeTotal / trials);
        replace(s.begin(), s.end(), '.', ',');
        csv << s << ";";
        s = to_string(standartTotal / trials);
        replace(s.begin(), s.end(), '.', ',');
        csv << s << ";";
        s = to_string(qsortTotal / trials);
        replace(s.begin(), s.end(), '.', ',');
        csv << s << ";";
        s = to_string(listTotal / trials);
        replace(s.begin(), s.end(), '.', ',');
        csv << s << "\n";
    }
    return 0;
}
