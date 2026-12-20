#pragma once

#include <cstdint>
#include <iostream>

class BooleanVector {
public:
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

	bool operator[](int index) const;

	BooleanVector& operator&=(const BooleanVector& other);
	BooleanVector& operator|=(const BooleanVector& other);
	BooleanVector& operator^=(const BooleanVector& other);
	BooleanVector& operator<<=(int shift);
	BooleanVector& operator>>=(int shift);

	BooleanVector operator~() const;
	BooleanVector operator<<(int shift) const;
	BooleanVector operator>>(int shift) const;

	void InvertBit(int index);

	void SetBits(int index, int count, bool value);

	void SetAll(bool value);

	int GetWeight() const;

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