#include "BitwiseSort.h"

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <random>


bool IsSorted(const int* arr, int size) {
    if (size <= 1) return true;
    if (arr == nullptr) return false;
    for (int i = 0; i < size - 1; ++i) {
        if (arr[i] > arr[i + 1]) {
            return false;
        }
    }
    return true;
}

bool IsSorted(const std::vector<int>& arr) {
    return IsSorted(arr.data(), static_cast<int>(arr.size()));
}

void BitwiseSort(int* a, int l, int r, int k) {
    if (l >= r || k < 0 || a == nullptr) {
        return;
    }

    int i = l;
    int j = r;
    const unsigned int mask = (1U << k);

    while (i <= j) {
        while (i <= j && (static_cast<unsigned int>(a[i]) & mask) == 0) {
            ++i;
        }
        while (i <= j && (static_cast<unsigned int>(a[j]) & mask) != 0) {
            --j;
        }
        if (i <= j) {
            std::swap(a[i], a[j]);
            ++i;
            --j;
        }
    }

    if (l < j) {
        BitwiseSort(a, l, j, k - 1);
    }
    if (i < r) {
        BitwiseSort(a, i, r, k - 1);
    }
}

void BitwiseSort(int* a, int size) {
    if (a == nullptr || size <= 1) {
        return;
    }

    
    int i = 0;
    int j = size - 1;
    const unsigned int sign_mask = (1U << 31);

    while (i <= j) {
        while (i <= j && (static_cast<unsigned int>(a[i]) & sign_mask) != 0) {
            ++i;
        }
        while (i <= j && (static_cast<unsigned int>(a[j]) & sign_mask) == 0) {
            --j;
        }
        if (i <= j) {
            std::swap(a[i], a[j]);
            ++i;
            --j;
        }
    }

    if (0 < j) {
        BitwiseSort(a, 0, j, 30);
    }
    if (i < size - 1) {
        BitwiseSort(a, i, size - 1, 30);
    }
}

void BitwiseSort(std::vector<int>& arr) {
    BitwiseSort(arr.data(), static_cast<int>(arr.size()));
}

std::vector<int> LoadOrCreateDataset(const std::string& filename, int size, int min_val, int max_val) {
    std::ifstream file(filename);
    if (!file.is_open()) file.open("../task6_bitwise_sort/" + filename);
    if (!file.is_open()) file.open("../../task6_bitwise_sort/" + filename);

    if (file.is_open()) {
        std::vector<int> arr(size);
        for (int i = 0; i < size; ++i) {
            if (!(file >> arr[i])) {
                break;
            }
        }
        file.close();
        return arr;
    }

    std::cout << "Creating " << filename << "...\n";
    std::mt19937 gen(1337 + size + min_val);
    std::uniform_int_distribution<int> dist(min_val, max_val);
    std::vector<int> arr(size);
    std::ofstream out(filename);
    if (!out.is_open()) {
        std::cerr << "Error: cannot create file " << filename << "\n";
        return arr;
    }
    for (int i = 0; i < size; ++i) {
        arr[i] = dist(gen);
        out << arr[i] << " ";
    }
    out.close();
    return arr;
}

double MeasureBitwiseSortTime(const std::vector<int>& original) {
    double total_ms = 0.0;
    const int runs_count = 3;

    for (int run = 0; run < runs_count; ++run) {
        std::vector<int> copy = original;

        auto start = std::chrono::high_resolution_clock::now();
        BitwiseSort(copy);
        auto end = std::chrono::high_resolution_clock::now();

        if (!IsSorted(copy)) {
            std::cout << "Error: Array not sorted!\n";
        }

        std::chrono::duration<double, std::milli> duration = end - start;
        total_ms += duration.count();
    }

    return total_ms / runs_count;
}