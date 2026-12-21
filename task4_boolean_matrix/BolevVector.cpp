#include "BolevVector.h"

#include <algorithm>
#include <cassert>
#include <cstring>
#include <string>

void BooleanVector::ClearUnusedBits() {
    if (data_ == nullptr || num_bits_ == 0) return;
    int rem = num_bits_ % 8;
    if (rem != 0) {
        uint8_t mask = static_cast<uint8_t>((1U << rem) - 1U);
        data_[num_bytes_ - 1] &= mask;
    }
}

BooleanVector::BooleanVector(int num_bits, bool initial_value) {
    if (num_bits > 0) {
        num_bits_ = num_bits;
        num_bytes_ = (num_bits_ + 7) / 8;
        data_ = new uint8_t[num_bytes_];
        uint8_t fill_byte = initial_value ? 0xFF : 0x00;
        for (int i = 0; i < num_bytes_; ++i) {
            data_[i] = fill_byte;
        }
        ClearUnusedBits();
    }
}

BooleanVector::BooleanVector(const char* bit_string) {
    if (bit_string != nullptr) {
        int len = static_cast<int>(std::strlen(bit_string));
        if (len > 0) {
            num_bits_ = len;
            num_bytes_ = (num_bits_ + 7) / 8;
            data_ = new uint8_t[num_bytes_]();
            for (int i = 0; i < num_bits_; ++i) {
                if (bit_string[i] == '1') {
                    SetBit(i, true);
                }
            }
        }
    }
}

BooleanVector::BooleanVector(const BooleanVector& other) {
    if (other.data_ != nullptr && other.num_bits_ > 0) {
        num_bits_ = other.num_bits_;
        num_bytes_ = other.num_bytes_;
        data_ = new uint8_t[num_bytes_];
        for (int i = 0; i < num_bytes_; ++i) {
            data_[i] = other.data_[i];
        }
    }
}

BooleanVector::~BooleanVector() {
    delete[] data_;
    data_ = nullptr;
    num_bits_ = 0;
    num_bytes_ = 0;
}

BooleanVector& BooleanVector::operator=(const BooleanVector& other) {
    if (this != &other) {
        BooleanVector temp(other);
        Swap(temp);
    }
    return *this;
}

void BooleanVector::Swap(BooleanVector& other) {
    std::swap(data_, other.data_);
    std::swap(num_bits_, other.num_bits_);
    std::swap(num_bytes_, other.num_bytes_);
}

void BooleanVector::Invert() {
    for (int i = 0; i < num_bytes_; ++i) {
        data_[i] = static_cast<uint8_t>(~data_[i]);
    }
    ClearUnusedBits();
}

void BooleanVector::SetBit(int index, bool value) {
    assert(index >= 0 && index < num_bits_);
    int byte_idx = index / 8;
    int bit_idx = index % 8;
    if (value) {
        data_[byte_idx] |= static_cast<uint8_t>(1U << bit_idx);
    }
    else {
        data_[byte_idx] &= static_cast<uint8_t>(~(1U << bit_idx));
    }
}

BooleanVector::BitReference BooleanVector::operator[](int index) {
    assert(index >= 0 && index < num_bits_);
    int byte_idx = index / 8;
    int bit_idx = index % 8;
    return BitReference(&data_[byte_idx], static_cast<uint8_t>(1U << bit_idx));
}

bool BooleanVector::operator[](int index) const {
    assert(index >= 0 && index < num_bits_);
    int byte_idx = index / 8;
    int bit_idx = index % 8;
    return (data_[byte_idx] & (1U << bit_idx)) != 0;
}

BooleanVector& BooleanVector::operator&=(const BooleanVector& other) {
    int min_bytes = std::min(num_bytes_, other.num_bytes_);
    for (int i = 0; i < min_bytes; ++i) {
        data_[i] &= other.data_[i];
    }
    for (int i = min_bytes; i < num_bytes_; ++i) {
        data_[i] = 0;
    }
    ClearUnusedBits();
    return *this;
}

BooleanVector& BooleanVector::operator|=(const BooleanVector& other) {
    int min_bytes = std::min(num_bytes_, other.num_bytes_);
    for (int i = 0; i < min_bytes; ++i) {
        data_[i] |= other.data_[i];
    }
    ClearUnusedBits();
    return *this;
}

BooleanVector& BooleanVector::operator^=(const BooleanVector& other) {
    int min_bytes = std::min(num_bytes_, other.num_bytes_);
    for (int i = 0; i < min_bytes; ++i) {
        data_[i] ^= other.data_[i];
    }
    ClearUnusedBits();
    return *this;
}

BooleanVector& BooleanVector::operator<<=(int shift) {
    if (shift <= 0 || num_bits_ == 0) return *this;
    if (shift >= num_bits_) {
        for (int i = 0; i < num_bytes_; ++i) data_[i] = 0;
        return *this;
    }
    for (int i = 0; i < num_bits_ - shift; ++i) {
        SetBit(i, (*this)[i + shift]);
    }
    for (int i = num_bits_ - shift; i < num_bits_; ++i) {
        SetBit(i, false);
    }
    return *this;
}

BooleanVector& BooleanVector::operator>>=(int shift) {
    if (shift <= 0 || num_bits_ == 0) return *this;
    if (shift >= num_bits_) {
        for (int i = 0; i < num_bytes_; ++i) data_[i] = 0;
        return *this;
    }
    for (int i = num_bits_ - 1; i >= shift; --i) {
        SetBit(i, (*this)[i - shift]);
    }
    for (int i = 0; i < shift; ++i) {
        SetBit(i, false);
    }
    return *this;
}

BooleanVector BooleanVector::operator~() const {
    BooleanVector res(*this);
    res.Invert();
    return res;
}

BooleanVector BooleanVector::operator<<(int shift) const {
    BooleanVector res(*this);
    res <<= shift;
    return res;
}

BooleanVector BooleanVector::operator>>(int shift) const {
    BooleanVector res(*this);
    res >>= shift;
    return res;
}

BooleanVector operator&(const BooleanVector& lhs, const BooleanVector& rhs) {
    BooleanVector res(lhs);
    res &= rhs;
    return res;
}

BooleanVector operator|(const BooleanVector& lhs, const BooleanVector& rhs) {
    BooleanVector res(lhs);
    res |= rhs;
    return res;
}

BooleanVector operator^(const BooleanVector& lhs, const BooleanVector& rhs) {
    BooleanVector res(lhs);
    res ^= rhs;
    return res;
}

std::ostream& operator<<(std::ostream& os, const BooleanVector& vec) {
    for (int i = 0; i < vec.GetLength(); ++i) {
        os << (vec[i] ? '1' : '0');
    }
    return os;
}

std::istream& operator>>(std::istream& is, BooleanVector& vec) {
    std::string str;
    if (is >> str) {
        vec = BooleanVector(str.c_str());
    }
    return is;
}

void BooleanVector::InvertBit(int index) {
    assert(index >= 0 && index < num_bits_);
    int byte_idx = index / 8;
    int bit_idx = index % 8;
    data_[byte_idx] ^= static_cast<uint8_t>(1U << bit_idx);
}

void BooleanVector::SetBits(int index, int count, bool value) {
    if (count <= 0 || index < 0 || index >= num_bits_) {
        return;
    }
    int end = std::min(num_bits_, index + count);
    for (int i = index; i < end; ++i) {
        SetBit(i, value);
    }
}

void BooleanVector::SetAll(bool value) {
    uint8_t fill_byte = value ? 0xFF : 0x00;
    for (int i = 0; i < num_bytes_; ++i) {
        data_[i] = fill_byte;
    }
    ClearUnusedBits();
}

int BooleanVector::GetWeight() const {
    int weight = 0;
    for (int i = 0; i < num_bytes_; ++i) {
        uint8_t b = data_[i];
        while (b != 0) {
            b &= static_cast<uint8_t>(b - 1);
            ++weight;
        }
    }
    return weight;
}