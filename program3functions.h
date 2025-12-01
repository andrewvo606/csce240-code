// Copyright 2025 aatran

#ifndef PROGRAM3FUNCTIONS_H
#define PROGRAM3FUNCTIONS_H

#include "p3compares.h"

void RemoveValues(int arr[], int size, int value);
void ShiftArray(int arr[], int size, int shift);
bool IsAnagram(char a[], char b[], bool caseSensitive = false);
bool Replace1With2(char arr[], int size, char find, char rep1, char rep2);
void SwapRowsAndColumns(int arr[][kSquareSize]);

#endif
