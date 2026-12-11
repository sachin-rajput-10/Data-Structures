
#include <bits/stdc++.h>
using namespace std;

int main() {
    int size;

    cout << "Enter the size of the array" << endl;
    cin >> size;

int array[size];

    cout << "Enter the elements of array" << endl;

    for (int i = 0; i < size; i++) {
        cin >> array[i];
    }

    cout << "These are your elements:" << endl;

    for (int i = 0; i < size; i++) {
        cout << array[i] << " ";
    }

    return 0;
}
