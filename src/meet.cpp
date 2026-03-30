#include "meet.hpp"
#include <fstream>
#include <iostream>
#include <cctype>

using namespace std;

double findMedianFromFile(const char* filename) {
    ifstream fin(filename);

    if (!fin) {
        cerr << "Error: Could not open file." << endl;
        return -1;
    }

    int capacity = 10;
    int size = 0;
    int* data = new int[capacity];

    int number = 0;
    bool inNumber = false;
    bool negative = false;
    char ch;

    while (fin.get(ch)) {
        if (ch == '-' && !inNumber) {
            negative = true;
            inNumber = true;
            number = 0;
        }
        else if (isdigit(static_cast<unsigned char>(ch))) {
            if (!inNumber) {
                inNumber = true;
                number = 0;
                negative = false;
            }
            number = number * 10 + (ch - '0');
        }
        else if (ch == ',' || ch == '\n' || ch == '\r' || isspace(static_cast<unsigned char>(ch))) {
            if (inNumber) {
                if (negative) {
                    number = -number;
                }

                if (size == capacity) {
                    capacity *= 2;
                    int* bigger = new int[capacity];
                    for (int i = 0; i < size; i++) {
                        bigger[i] = data[i];
                    }
                    delete[] data;
                    data = bigger;
                }

                data[size] = number;
                size++;

                number = 0;
                inNumber = false;
                negative = false;
            }
        }
    }

    // In case the file ends right after a number
    if (inNumber) {
        if (negative) {
            number = -number;
        }

        if (size == capacity) {
            capacity *= 2;
            int* bigger = new int[capacity];
            for (int i = 0; i < size; i++) {
                bigger[i] = data[i];
            }
            delete[] data;
            data = bigger;
        }

        data[size] = number;
        size++;
    }

    fin.close();

    if (size == 0) {
        delete[] data;
        cerr << "Error: File is empty." << endl;
        return -1;
    }

    double median;

    if (size % 2 == 1) {
        median = data[size / 2];
    } else {
        median = (data[size / 2 - 1] + data[size / 2]) / 2.0;
    }

    delete[] data;
    return median;
}