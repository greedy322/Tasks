#pragma once

#include <algorithm>
#include <cassert>

template <typename ItemType>
DynamicArray<ItemType>::DynamicArray(const ItemType* data, int size) {
    if (data != nullptr && size > 0) {
        size_ = size;
        data_ = new ItemType[size_];
        for (int i = 0; i < size_; ++i) {
            data_[i] = data[i];
        }
    }
}

template <typename ItemType>
DynamicArray<ItemType>::DynamicArray(const DynamicArray<ItemType>& other) {
    if (other.data_ != nullptr && other.size_ > 0) {
        size_ = other.size_;
        data_ = new ItemType[size_];
        for (int i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }
}

template <typename ItemType>
DynamicArray<ItemType>::DynamicArray(DynamicArray<ItemType>&& other) noexcept
    : data_(other.data_), size_(other.size_) {
    other.data_ = nullptr;
    other.size_ = 0;
}

template <typename ItemType>
DynamicArray<ItemType>::~DynamicArray() {
    delete[] data_;
    data_ = nullptr;
    size_ = 0;
}

template <typename ItemType>
DynamicArray<ItemType>& DynamicArray<ItemType>::operator=(const DynamicArray<ItemType>& other) {
    if (this != &other) {
        delete[] data_;
        data_ = nullptr;
        size_ = 0;

        if (other.data_ != nullptr && other.size_ > 0) {
            size_ = other.size_;
            data_ = new ItemType[size_];
            for (int i = 0; i < size_; ++i) {
                data_[i] = other.data_[i];
            }
        }
    }
    return *this;
}

template <typename ItemType>
DynamicArray<ItemType>& DynamicArray<ItemType>::operator=(DynamicArray<ItemType>&& other) noexcept {
    if (this != &other) {
        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        other.data_ = nullptr;
        other.size_ = 0;
    }
    return *this;
}

template <typename ItemType>
ItemType& DynamicArray<ItemType>::operator[](int index) {
    assert(index >= 0 && index < size_);
    return data_[index];
}

template <typename ItemType>
const ItemType& DynamicArray<ItemType>::operator[](int index) const {
    assert(index >= 0 && index < size_);
    return data_[index];
}

template <typename ItemType>
void DynamicArray<ItemType>::Swap(DynamicArray<ItemType>& other) {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
}

template <typename ItemType>
int DynamicArray<ItemType>::Find(const ItemType& value) const {
    for (int i = 0; i < size_; ++i) {
        if (data_[i] == value) {
            return i;
        }
    }
    return -1;
}

template <typename ItemType>
void DynamicArray<ItemType>::Sort() {
    for (int i = 1; i < size_; ++i) {
        ItemType key = data_[i];
        int j = i - 1;
        while (j >= 0 && data_[j] > key) {
            data_[j + 1] = data_[j];
            --j;
        }
        data_[j + 1] = key;
    }
}

template <typename ItemType>
bool DynamicArray<ItemType>::Insert(int index, const ItemType& value) {
    if (index < 0 || index > size_) {
        return false;
    }

    ItemType* new_data = new ItemType[size_ + 1];
    for (int i = 0; i < index; ++i) {
        new_data[i] = data_[i];
    }
    new_data[index] = value;
    for (int i = index; i < size_; ++i) {
        new_data[i + 1] = data_[i];
    }

    delete[] data_;
    data_ = new_data;
    ++size_;
    return true;
}

template <typename ItemType>
bool DynamicArray<ItemType>::RemoveAt(int index) {
    if (index < 0 || index >= size_) {
        return false;
    }

    if (size_ == 1) {
        delete[] data_;
        data_ = nullptr;
        size_ = 0;
        return true;
    }

    ItemType* new_data = new ItemType[size_ - 1];
    for (int i = 0; i < index; ++i) {
        new_data[i] = data_[i];
    }
    for (int i = index + 1; i < size_; ++i) {
        new_data[i - 1] = data_[i];
    }

    delete[] data_;
    data_ = new_data;
    --size_;
    return true;
}

template <typename ItemType>
bool DynamicArray<ItemType>::Remove(const ItemType& value) {
    int idx = Find(value);
    if (idx == -1) {
        return false;
    }
    return RemoveAt(idx);
}

template <typename ItemType>
int DynamicArray<ItemType>::RemoveAll(const ItemType& value) {
    int count = 0;
    for (int i = 0; i < size_; ++i) {
        if (data_[i] == value) {
            ++count;
        }
    }

    if (count == 0) {
        return 0;
    }

    int new_size = size_ - count;
    if (new_size == 0) {
        delete[] data_;
        data_ = nullptr;
        size_ = 0;
        return count;
    }

    ItemType* new_data = new ItemType[new_size];
    int dest = 0;
    for (int i = 0; i < size_; ++i) {
        if (data_[i] != value) {
            new_data[dest++] = data_[i];
        }
    }

    delete[] data_;
    data_ = new_data;
    size_ = new_size;
    return count;
}

template <typename ItemType>
ItemType DynamicArray<ItemType>::GetMin() const {
    assert(size_ > 0);
    ItemType min_val = data_[0];
    for (int i = 1; i < size_; ++i) {
        if (data_[i] < min_val) {
            min_val = data_[i];
        }
    }
    return min_val;
}

template <typename ItemType>
ItemType DynamicArray<ItemType>::GetMax() const {
    assert(size_ > 0);
    ItemType max_val = data_[0];
    for (int i = 1; i < size_; ++i) {
        if (data_[i] > max_val) {
            max_val = data_[i];
        }
    }
    return max_val;
}

template <typename ItemType>
typename DynamicArray<ItemType>::iterator DynamicArray<ItemType>::Insert(iterator pos, const ItemType& value) {
    int index = static_cast<int>(pos.ptr_ - data_);
    assert(index >= 0 && index <= size_);
    Insert(index, value);
    return iterator(data_ + index);
}

template <typename ItemType>
typename DynamicArray<ItemType>::iterator DynamicArray<ItemType>::Erase(iterator pos) {
    int index = static_cast<int>(pos.ptr_ - data_);
    assert(index >= 0 && index < size_);
    RemoveAt(index);
    return iterator(data_ + index);
}

template <typename ItemType>
typename DynamicArray<ItemType>::iterator DynamicArray<ItemType>::Erase(iterator first, iterator last) {
    int start_idx = static_cast<int>(first.ptr_ - data_);
    int end_idx = static_cast<int>(last.ptr_ - data_);
    assert(start_idx >= 0 && start_idx <= end_idx && end_idx <= size_);

    int count = end_idx - start_idx;
    if (count == 0) {
        return first;
    }

    int new_size = size_ - count;
    if (new_size == 0) {
        delete[] data_;
        data_ = nullptr;
        size_ = 0;
        return end();
    }

    ItemType* new_data = new ItemType[new_size];
    for (int i = 0; i < start_idx; ++i) {
        new_data[i] = data_[i];
    }
    for (int i = end_idx; i < size_; ++i) {
        new_data[i - count] = data_[i];
    }

    delete[] data_;
    data_ = new_data;
    size_ = new_size;
    return iterator(data_ + start_idx);
}

template <typename ItemType>
DynamicArray<ItemType>& DynamicArray<ItemType>::operator+=(const ItemType& value) {
    Insert(size_, value);
    return *this;
}

template <typename ItemType>
DynamicArray<ItemType>& DynamicArray<ItemType>::operator+=(const DynamicArray<ItemType>& other) {
    if (other.size_ == 0) {
        return *this;
    }

    int new_size = size_ + other.size_;
    ItemType* new_data = new ItemType[new_size];

    for (int i = 0; i < size_; ++i) {
        new_data[i] = data_[i];
    }
    for (int i = 0; i < other.size_; ++i) {
        new_data[size_ + i] = other.data_[i];
    }

    delete[] data_;
    data_ = new_data;
    size_ = new_size;
    return *this;
}

template <typename ItemType>
std::ostream& operator<<(std::ostream& os, const DynamicArray<ItemType>& arr) {
    os << "[";
    for (int i = 0; i < arr.GetSize(); ++i) {
        os << arr[i] << (i + 1 < arr.GetSize() ? ", " : "");
    }
    os << "]";
    return os;
}

template <typename ItemType>
std::istream& operator>>(std::istream& is, DynamicArray<ItemType>& arr) {
    int count = 0;
    if (!(is >> count) || count < 0) {
        return is;
    }
    arr = DynamicArray<ItemType>();
    for (int i = 0; i < count; ++i) {
        ItemType val;
        is >> val;
        arr.Insert(arr.GetSize(), val);
    }
    return is;
}

template <typename ItemType>
DynamicArray<ItemType> operator+(const DynamicArray<ItemType>& arr, const ItemType& value) {
    DynamicArray<ItemType> result = arr;
    result += value;
    return result;
}

template <typename ItemType>
DynamicArray<ItemType> operator+(const ItemType& value, const DynamicArray<ItemType>& arr) {
    return arr + value;
}

template <typename ItemType>
DynamicArray<ItemType> operator+(const DynamicArray<ItemType>& lhs, const DynamicArray<ItemType>& rhs) {
    DynamicArray<ItemType> result = lhs;
    result += rhs;
    return result;
}

template <typename ItemType>
bool operator==(const DynamicArray<ItemType>& lhs, const DynamicArray<ItemType>& rhs) {
    if (lhs.GetSize() != rhs.GetSize()) {
        return false;
    }
    for (int i = 0; i < lhs.GetSize(); ++i) {
        if (lhs[i] != rhs[i]) {
            return false;
        }
    }
    return true;
}

template <typename ItemType>
bool operator!=(const DynamicArray<ItemType>& lhs, const DynamicArray<ItemType>& rhs) {
    return !(lhs == rhs);
}