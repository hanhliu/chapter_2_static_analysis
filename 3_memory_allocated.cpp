#include <iostream>
using namespace std;

// 1. Cấp phát trên stack
void demoStack() {
    int x = 10;
    cout << "demoStack: x = " << x << endl;
}

// 2. Cấp phát trên heap với new / delete
void demoHeap() {
    int *p = new int;
    *p = 20;
    cout << "demoHeap: *p = " << *p << endl;
    delete p;              
    p = nullptr;
}

// 3. Cấp phát mảng động new[] / delete[]
void demoDynamicArray() {
    int n = 5;
    int *arr = new int[n]; 
    for (int i = 0; i < n; ++i) {
        arr[i] = i * i;
    }
    cout << "demoDynamicArray: ";
    for (int i = 0; i < n; ++i) {
        cout << arr[i] << " ";
    }
    cout << endl;
    delete[] arr;
    arr = nullptr;
}


int main() {
    demoStack();
    demoHeap();
    demoDynamicArray();
    return 0;
}
