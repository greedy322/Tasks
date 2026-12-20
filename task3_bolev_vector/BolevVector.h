#pragma once

#include <cstdint>
#include <iostream>

class BooleanVector {
public:
    class BitReference {
    public:
        BitReference(uint8_t* byte_ptr, uint8_t mask)
            : byte_ptr_(byte_ptr), mask_(mask) {
        }

        operator bool() const {
            return (*byte_ptr_ & mask_) != 0;
        }

        BitReference& operator=(bool value) {
            if (value) {
                *byte_ptr_ |= mask_;
            }
            else {
                *byte_ptr_ &= static_cast<uint8_t>(~mask_);
            }
            return *this;
        }

        BitReference& operator=(const BitReference& other) {
            return *this = static_cast<bool>(other);
        }

        BitReference& operator&=(bool value) {
            return *this = (static_cast<bool>(*this) && value);
        }

        BitReference& operator|=(bool value) {
            return *this = (static_cast<bool>(*this) || value);
        }

        BitReference& operator^=(bool value) {
            if (value) {
                *byte_ptr_ ^= mask_;
            }
            return *this;
        }

        bool operator~() const {
            return !static_cast<bool>(*this);
        }

    private:
        uint8_t* byte_ptr_;
        uint8_t mask_;
    };

	BooleanVector() = default;
	BooleanVector(int num_bits, bool initial_value = false);
	BooleanVector(const char* bit_string);
	BooleanVector(const BooleanVector& other);
	~BooleanVector();

	BooleanVector& operator=(const BooleanVector& other);

	int GetLength() const { return num_bits_; }
	void Swap(BooleanVector& other);

	void Invert();
	void SetBit(int index, bool value);
    void InvertBit(int index);
    void SetBits(int index, int count, bool value);
    void SetAll(bool value);
    int GetWeight() const;

    BitReference operator[](int index);
	bool operator[](int index) const;

	BooleanVector& operator&=(const BooleanVector& other);
	BooleanVector& operator|=(const BooleanVector& other);
	BooleanVector& operator^=(const BooleanVector& other);
	BooleanVector& operator<<=(int shift);
	BooleanVector& operator>>=(int shift);

	BooleanVector operator~() const;
	BooleanVector operator<<(int shift) const;
	BooleanVector operator>>(int shift) const;


private:
	void ClearUnusedBits(); 

	uint8_t* data_ = nullptr;
	int num_bits_ = 0;
	int num_bytes_ = 0;
};

BooleanVector operator&(const BooleanVector& lhs, const BooleanVector& rhs);
BooleanVector operator|(const BooleanVector& lhs, const BooleanVector& rhs);
BooleanVector operator^(const BooleanVector& lhs, const BooleanVector& rhs);

std::ostream& operator<<(std::ostream& os, const BooleanVector& vec);
std::istream& operator>>(std::istream& is, BooleanVector& vec);