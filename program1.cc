// Copyright 2025 aatran

#include <iostream>

using std::cout;
using std::cin;
using std::endl;

void printTime(int totalSeconds) {
    int hours   = totalSeconds / 3600;
    int minutes = (totalSeconds % 3600) / 60;
    int seconds = totalSeconds % 60;

    if (hours > 0) {
        cout << hours << ":";
        if (minutes < 10) cout << "0";
        cout << minutes << ":";
        if (seconds < 10) cout << "0";
        cout << seconds;
    } else {
        if (minutes < 10) cout << "0";
        cout << minutes << ":";
        if (seconds < 10) cout << "0";
        cout << seconds;
    }
}

void reportErrorAndSummary(int inputIndex, int count, int fastest, int total) {
    cout << "Input " << inputIndex << " did not match expected format." << endl;
    cout << "Fastest and total running times are based on the first "
         << count << " valid times read." << endl;
    cout << "Fastest mile time: ";
    printTime(fastest < 0 ? 0 : fastest);  // if none yet, print 00:00
    cout << endl;
    cout << "Total running time: ";
    printTime(total);                       // 0 => 00:00
    cout << endl;
    }

int main() {
    int count = 0;
    int totalTime = 0;
    int fastestTime = -1;
    int inputIndex = 0;

    while (true) {
        char c1;
        if (!(cin >> c1)) break;
        inputIndex++;

        if (c1 == 'q') break;
        if (c1 < '0' || c1 > '9') {
            reportErrorAndSummary(inputIndex, count, fastestTime, totalTime);
            return 0;
        }

        char c2, colon, s1, s2;
        if (!(cin >> c2 >> colon >> s1 >> s2)) {
            reportErrorAndSummary(inputIndex, count, fastestTime, totalTime);
            return 0;
        }

        if (colon != ':' ||
            c2 < '0' || c2 > '9' ||
            s1 < '0' || s1 > '9' ||
            s2 < '0' || s2 > '9') {
            reportErrorAndSummary(inputIndex, count, fastestTime, totalTime);
            return 0;
        }

        int minutes = (c1 - '0') * 10 + (c2 - '0');
        int seconds = (s1 - '0') * 10 + (s2 - '0');

        if (minutes < 0 || minutes >= 60 || seconds < 0 || seconds >= 60) {
            reportErrorAndSummary(inputIndex, count, fastestTime, totalTime);
            return 0;
        }

        int t = minutes * 60 + seconds;
        totalTime += t;
        count++;
        if (fastestTime == -1 || t < fastestTime) fastestTime = t;
    }

    if (count > 0) {
        cout << count << " valid " << (count == 1 ? "time" : "times") << " read." << endl;
        cout << "Fastest mile time: ";
        printTime(fastestTime);
        cout << endl;
        cout << "Total running time: ";
        printTime(totalTime);
        cout << endl;
    }

    return 0;
}
