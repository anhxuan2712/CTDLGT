#include <iostream>


using namespace std;

void quicksort(int a[], int l, int r) {
    if (l >= r) return;
    
    int pivot = a[l + (r - l) / 2]; // Tránh tràn số so với (l + r) / 2
    int i = l;
    int j = r;
    
    while (i <= j) {
        while (a[i] < pivot) i++;
        while (a[j] > pivot) j--;
        if (i <= j) {
            swap(a[i], a[j]);
            i++;
            j--;
        }
    }
    
    if (l < j) quicksort(a, l, j);
    if (i < r) quicksort(a, i, r);
}

int main() {
    int a[] = {38, 27, 43, 3, 9, 82, 10};
    int n = sizeof(a) / sizeof(a[0]);

    cout << "Mang truoc khi sap xep: ";
    for (int i = 0; i < n; i++) {
        cout << a[i] << " ";
    }
    cout << endl;

    quicksort(a, 0, n - 1);

    cout << "Mang sau khi sap xep: ";
    for (int i = 0; i < n; i++) {
        cout << a[i] << " ";
    }
    cout << endl;

    return 0;
}