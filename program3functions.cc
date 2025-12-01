// Copyright 2025 aatran

#include "program3functions.h"

static bool isAlpha(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

static char toLowerAscii(char c) {
    if (c >= 'A' && c <= 'Z') return char(c - 'A' + 'a');
    return c;
}

static int cstrLenBounded(const char* s, int maxSize) {
    int i = 0;
    while (i < maxSize && s[i] != '\0') ++i;
    return i;
}

void RemoveValues(int arr[], int size, int value) {
    int w = 0;
    for (int r = 0; r < size; ++r) {
        if (arr[r] != value) arr[w++] = arr[r];
    }
    for (int i = w; i < size; ++i) arr[i] = -999;
}

static void reverseRange(int arr[], int l, int r) {
    while (l < r) {
        int t = arr[l];
        arr[l] = arr[r];
        arr[r] = t;
        ++l; --r;
    }
}

void ShiftArray(int arr[], int size, int shift) {
    if (size <= 0) return;
    int k = shift % size;
    if (k < 0) k += size;          // left-rotate by k
    if (k == 0) return;
    reverseRange(arr, 0, k - 1);
    reverseRange(arr, k, size - 1);
    reverseRange(arr, 0, size - 1);
}

bool IsAnagram(char a[], char b[], bool caseSensitive) {
    if (caseSensitive) {
        int fa[52] = {0}, fb[52] = {0};
        for (int i = 0; a[i] != '\0'; ++i) {
            char c = a[i];
            if (!isAlpha(c)) continue;
            if (c >= 'A' && c <= 'Z') fa[c - 'A']++;
            else fa[26 + (c - 'a')]++;
        }
        for (int i = 0; b[i] != '\0'; ++i) {
            char c = b[i];
            if (!isAlpha(c)) continue;
            if (c >= 'A' && c <= 'Z') fb[c - 'A']++;
            else fb[26 + (c - 'a')]++;
        }
        for (int i = 0; i < 52; ++i) if (fa[i] != fb[i]) return false;
        return true;
    } else {
        int fa[26] = {0}, fb[26] = {0};
        for (int i = 0; a[i] != '\0'; ++i) {
            char c = a[i];
            if (!isAlpha(c)) continue;
            c = toLowerAscii(c);
            fa[c - 'a']++;
        }
        for (int i = 0; b[i] != '\0'; ++i) {
            char c = b[i];
            if (!isAlpha(c)) continue;
            c = toLowerAscii(c);
            fb[c - 'a']++;
        }
        for (int i = 0; i < 26; ++i) if (fa[i] != fb[i]) return false;
        return true;
    }
}

bool Replace1With2(char arr[], int size, char find, char rep1, char rep2) {
    int len = cstrLenBounded(arr, size);
    if (len >= size) return false;              // no '\0' within bounds
    int count = 0;
    for (int i = 0; i < len; ++i) if (arr[i] == find) ++count;
    int newLen = len + count;                   // +1 char per replacement
    if (newLen >= size) return false;           // need room for '\0'
    int i = len - 1;
    int j = newLen - 1;
    arr[newLen] = '\0';
    while (i >= 0) {
        if (arr[i] == find) {
            arr[j--] = rep2;
            arr[j--] = rep1;
            --i;
        } else {
            arr[j--] = arr[i--];
        }
    }
    return true;
}

void SwapRowsAndColumns(int arr[][kSquareSize]) {
    for (int i = 0; i < kSquareSize; ++i) {
        for (int j = i + 1; j < kSquareSize; ++j) {
            int t = arr[i][j];
            arr[i][j] = arr[j][i];
            arr[j][i] = t;
        }
    }
}
