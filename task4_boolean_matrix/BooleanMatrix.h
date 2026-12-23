#pragma once

#include <iostream>

#include "BolevVector.h"
#include "DynamicArray.h"

class BooleanMatrix {
public:
	BooleanMatrix() = default;
	BooleanMatrix(int num_rows, int num_cols, bool initial_value = false);
	BooleanMatrix(const char* const* char_matrix, int num_rows);
	BooleanMatrix(const BooleanMatrix& other);
	~BooleanMatrix();

	BooleanMatrix& operator=(const BooleanMatrix& other);

	int GetRows() const { return rows_.GetSize(); }
	int GetCols() const { return num_cols_; }
	void Swap(BooleanMatrix& other);

	BooleanVector& operator[](int row_index);
	const BooleanVector& operator[](int row_index) const;

	int GetWeight() const;

	BooleanVector GetAllRowsConjunction() const;

	BooleanVector GetAllRowsDisjunction() const;
	int GetRowWeight(int row_index) const;
	void InvertBit(int row_index, int col_index);
	void SetBit(int row_index, int col_index, bool value);

	BooleanMatrix& operator&=(const BooleanMatrix& other);
	BooleanMatrix& operator|=(const BooleanMatrix& other);
	BooleanMatrix& operator^=(const BooleanMatrix& other); 
	BooleanMatrix operator~() const;

	void InvertBits(int row_index, int col_index, int count);

	void SetBits(int row_index, int col_index, int count, bool value);

private:
	DynamicArray<BooleanVector> rows_;
	int num_cols_ = 0;
};

BooleanMatrix operator&(const BooleanMatrix& lhs, const BooleanMatrix& rhs);
BooleanMatrix operator|(const BooleanMatrix& lhs, const BooleanMatrix& rhs);
BooleanMatrix operator^(const BooleanMatrix& lhs, const BooleanMatrix& rhs);

std::ostream& operator<<(std::ostream& os, const BooleanMatrix& matrix);
std::istream& operator>>(std::istream& is, BooleanMatrix& matrix);