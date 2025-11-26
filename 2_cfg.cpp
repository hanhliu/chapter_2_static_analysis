#include <iostream>
using namespace std;

int main() {
    int x;
    cin >> x;

    int sum = 0;

    if (x > 0) {
        sum = x;
    } else {
        sum = -x;
    }

    while (sum > 10) {
        sum = sum / 2;
    }

    if (sum == 5) {
        cout << "Result is 5" << endl;
    } else {
        cout << "Result is not 5" << endl;
    }

    cout << "Finished" << endl;
    return 0;
}
