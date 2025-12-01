// Copyright 2025 aatran

// main

#include<iostream>
using std::cin;
using std::cout;
using std::endl;

#include "program2functions.h"

// compare the two dates where -1 if first < second and 0 if equal and 1 if first > second
int CompareDates(int m1, int d1, int y1, int m2, int d2, int y2) {
    if (y1 != y2) return (y1 < y2) ? -1 : 1;
    if (m1 != m2) return (m1 < m2) ? -1 : 1;
    if (d1 != d2) return (d1 < d2) ? -1 : 1;
    return 0;
}

int main() {
    int m1, d1, y1, m2, d2, y2;
    char s1, s2, s3, s4;

    cin >> m1 >> s1 >> d1 >> s2 >> y1 >> m2 >> s3 >> d2 >> s4 >> y2;

    if (!ValidDate(m1, d1, y1)) {
        cout << m1 << "/" << d1 << "/" << y1 << " is not a valid date." << endl;
        return 0;
    }
    if (!ValidDate(m2, d2, y2)) {
        cout << m2 << "/" << d2 << "/" << y2 << " is not a valid date." << endl;
    }

    int relation = CompareDates(m1, d1, y1, m2, d2, y2);
    int a_m = m1, a_d = d1, a_y = y1;
    int b_m = m2, b_d = d2, b_y = y2;
    int days = 0;

    if (relation < 0) {
        while (CompareDates(a_m, a_d, a_y, b_m, b_d, b_y) != 0) {
            NextDate(a_m, a_d, a_y);
            ++days;
        }
        cout << m1 << "/" << d1 << "/" << y1
             << " is " << days << " days before "
             << m2 << "/" << d2 << "/" << y2 << endl;
    } else if (relation > 0) {
        while (CompareDates(b_m, b_d, b_y, a_m, a_d, a_y) != 0) {
            NextDate(b_m, b_d, b_y);
            ++days;
        }
        cout << m1 << "/" << d1 << "/" << y1
             << " is " << days << " days after "
             <<m2 << "/" << d2 << "/" << y2 << endl;
    } else {
        cout << m1 << "/" << d1 << "/" << y1
             << " is 0 days before "
             << m2 << "/" << d2 << "/" << y2 << endl;
    }

    return 0;
}