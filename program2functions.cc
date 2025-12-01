// Copyright 2025 aatran

// Implementations for date utilities

#include "program2functions.h"

bool LeapYear(int year) {
    if (year % 400 == 0) return true;
    if (year % 100 == 0) return false;
    return (year % 4 ==0);
}

int LastDayOfMonth(int month, int year) {
    if (month < 1 || month > 12) return 0;

    if (month == 1 || month == 3 || month == 5 || month == 7 || 
    month == 8 || month == 10 || month == 12) {
        return 31;
    }

    if (month == 4 || month == 6 || month == 9 || month == 11) return 30;

    if (month == 2) {
        if (year <= 0) return 0;
        return LeapYear(year) ? 29 : 28;
    }

    return 0;
}

bool ValidDate(int month, int day, int year) {
    if (year <= 0) return false;
    if ( month < 1 || month > 12) return false;

    int last = (month == 2) ? LastDayOfMonth(month, year) : LastDayOfMonth(month);
    if (last == 0) return false;

    return (day >= 1 && day <= last);
}

void NextDate(int& month, int& day, int& year) {
    if (!ValidDate(month, day, year)) return;

    int last = (month == 2) ? LastDayOfMonth(month, year) : LastDayOfMonth(month);
    if (day < last) {
        ++day;
        return;
    }

    day = 1;
    if (month < 12) {
        ++month;
    } else {
        month = 1;
        ++year;
    }
}

void PreviousDate(int& month, int& day, int& year) {
    if (!ValidDate(month, day, year)) return;

    if (day > 1) {
        --day;
        return;
    }

    if (month > 1) {
        --month;
    } else {
        month = 12;
        --year;
    }

    day = (month == 2) ? LastDayOfMonth(month, year) : LastDayOfMonth(month);
}