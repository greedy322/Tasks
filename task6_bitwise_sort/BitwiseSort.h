#pragma once

#include <string>
#include <vector>

bool IsSorted(const int* arr, int size);
bool IsSorted(const std::vector<int>& arr);

void BitwiseSort(int* a, int l, int r, int k);
void BitwiseSort(int* a, int size);
void BitwiseSort(std::vector<int>& arr);

std::vector<int> LoadOrCreateDataset(const std::string& filename, int size, int min_val, int max_val);

double MeasureBitwiseSortTime(const std::vector<int>& original);