#include <iostream>
#include "src/meet.hpp"

using namespace std;

int main() {
    char filename[200];

    cout << "Enter the filename: ";
    cin >> filename;

    double median = findMedianFromFile(filename);

    if (median != -1) {
        cout << "The median of the dataset is " << median << endl;
    }

    return 0;
}