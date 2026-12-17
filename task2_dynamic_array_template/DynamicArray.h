#pragma once

#include <iostream>

template <typename ItemType>
class DynamicArray {
public:
    class iterator {
    public:
        iterator(ItemType* ptr = nullptr) : ptr_(ptr) {}
        ItemType& operator*() const { return *ptr_; }
        ItemType* operator->() const { return ptr_; }
        iterator& operator++() { ++ptr_; return *this; }
        iterator operator++(int) { iterator tmp = *this; ++ptr_; return tmp; }
        iterator& operator--() { --ptr_; return *this; }
        iterator operator--(int) { iterator tmp = *this; --ptr_; return tmp; }
        bool operator==(const iterator& other) const { return ptr_ == other.ptr_; }
        bool operator!=(const iterator& other) const { return ptr_ != other.ptr_; }

    private:
        ItemType* ptr_ = nullptr;
        friend class DynamicArray<ItemType>;
    };

    class const_iterator {
    public:
        const_iterator(const ItemType* ptr = nullptr) : ptr_(ptr) {}
        const ItemType& operator*() const { return *ptr_; }
        const ItemType* operator->() const { return ptr_; }
        const_iterator& operator++() { ++ptr_; return *this; }
        const_iterator operator++(int) { const_iterator tmp = *this; ++ptr_; return tmp; }
        const_iterator& operator--() { --ptr_; return *this; }
        const_iterator operator--(int) { const_iterator tmp = *this; --ptr_; return tmp; }
        bool operator==(const const_iterator& other) const { return ptr_ == other.ptr_; }
        bool operator!=(const const_iterator& other) const { return ptr_ != other.ptr_; }

    private:
        const ItemType* ptr_ = nullptr;
        friend class DynamicArray<ItemType>;
    };

    iterator begin() { return iterator(data_); }
    iterator end() { return iterator(data_ + size_); }
    const_iterator begin() const { return const_iterator(data_); }
    const_iterator end() const { return const_iterator(data_ + size_); }
    const_iterator cbegin() const { return const_iterator(data_); }
    const_iterator cend() const { return const_iterator(data_ + size_); }

    DynamicArray() = default;
    DynamicArray(const ItemType* data, int size);
    DynamicArray(const DynamicArray& other);
    DynamicArray(DynamicArray&& other) noexcept;
    ~DynamicArray();

    DynamicArray& operator=(const DynamicArray& other);
    DynamicArray& operator=(DynamicArray&& other) noexcept;

    int GetSize() const { return size_; }

    ItemType& operator[](int index);
    const ItemType& operator[](int index) const;

    void Swap(DynamicArray& other);

    int Find(const ItemType& value) const;
    void Sort();

    bool Insert(int index, const ItemType& value);
    bool RemoveAt(int index);
    bool Remove(const ItemType& value);
    int RemoveAll(const ItemType& value);

    ItemType GetMin() const;
    ItemType GetMax() const;

    iterator Insert(iterator pos, const ItemType& value);
    iterator Erase(iterator pos);
    iterator Erase(iterator first, iterator last);

    DynamicArray& operator+=(const ItemType& value);
    DynamicArray& operator+=(const DynamicArray& other);

private:
    ItemType* data_ = nullptr;
    int size_ = 0;
};

template <typename ItemType>
std::ostream& operator<<(std::ostream& os, const DynamicArray<ItemType>& arr);

template <typename ItemType>
std::istream& operator>>(std::istream& is, DynamicArray<ItemType>& arr);

template <typename ItemType>
DynamicArray<ItemType> operator+(const DynamicArray<ItemType>& arr, const ItemType& value);

template <typename ItemType>
DynamicArray<ItemType> operator+(const ItemType& value, const DynamicArray<ItemType>& arr);

template <typename ItemType>
DynamicArray<ItemType> operator+(const DynamicArray<ItemType>& lhs, const DynamicArray<ItemType>& rhs);

template <typename ItemType>
bool operator==(const DynamicArray<ItemType>& lhs, const DynamicArray<ItemType>& rhs);

template <typename ItemType>
bool operator!=(const DynamicArray<ItemType>& lhs, const DynamicArray<ItemType>& rhs);

#include "DynamicArray.inl"