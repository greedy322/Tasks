#include "BitwiseSort.h"

#include <algorithm>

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