#include "BooleanMatrix.h"

#include <algorithm>
#include <cassert>

BooleanMatrix::BooleanMatrix(int num_rows, int num_cols, bool initial_value) {
    if (num_rows > 0 && num_cols > 0) {
        num_cols_ = num_cols;
        BooleanVector row_template(num_cols, initial_value);
        for (int i = 0; i < num_rows; ++i) {
            rows_ += row_template;
        }
    }
}

BooleanMatrix::BooleanMatrix(const char* const* char_matrix, int num_rows) {
    if (char_matrix != nullptr && num_rows > 0) {
        for (int i = 0; i < num_rows; ++i) {
            BooleanVector row(char_matrix[i]);
            if (i == 0) {
                num_cols_ = row.GetLength();
            }
            rows_ += row;
        }
    }
}

BooleanMatrix::BooleanMatrix(const BooleanMatrix& other)
    : rows_(other.rows_), num_cols_(other.num_cols_) {
}

BooleanMatrix::~BooleanMatrix() = default;

BooleanMatrix& BooleanMatrix::operator=(const BooleanMatrix& other) {
    if (this != &other) {
        rows_ = other.rows_;
        num_cols_ = other.num_cols_;
    }
    return *this;
}

void BooleanMatrix::Swap(BooleanMatrix& other) {
    rows_.Swap(other.rows_);
    std::swap(num_cols_, other.num_cols_);
}

BooleanVector& BooleanMatrix::operator[](int row_index) {
    assert(row_index >= 0 && row_index < GetRows());
    return rows_[row_index];
}

const BooleanVector& BooleanMatrix::operator[](int row_index) const {
    assert(row_index >= 0 && row_index < GetRows());
    return rows_[row_index];
}

int BooleanMatrix::GetWeight() const {
    int total_weight = 0;
    for (int i = 0; i < GetRows(); ++i) {
        total_weight += rows_[i].GetWeight();
    }
    return total_weight;
}

BooleanVector BooleanMatrix::GetAllRowsConjunction() const {
    if (GetRows() == 0) {
        return BooleanVector();
    }
    BooleanVector result(rows_[0]);
    for (int i = 1; i < GetRows(); ++i) {
        result &= rows_[i];
    }
    return result;
}

BooleanMatrix& BooleanMatrix::operator&=(const BooleanMatrix& other) {
    int min_rows = std::min(GetRows(), other.GetRows());
    for (int i = 0; i < min_rows; ++i) {
        rows_[i] &= other.rows_[i];
    }
    for (int i = min_rows; i < GetRows(); ++i) {
        rows_[i].SetAll(false);
    }
    return *this;
}

BooleanMatrix& BooleanMatrix::operator|=(const BooleanMatrix& other) {
    int min_rows = std::min(GetRows(), other.GetRows());
    for (int i = 0; i < min_rows; ++i) {
        rows_[i] |= other.rows_[i];
    }
    return *this;
}

BooleanMatrix operator&(const BooleanMatrix& lhs, const BooleanMatrix& rhs) {
    BooleanMatrix result(lhs);
    result &= rhs;
    return result;
}

BooleanMatrix operator|(const BooleanMatrix& lhs, const BooleanMatrix& rhs) {
    BooleanMatrix result(lhs);
    result |= rhs;
    return result;
}

std::ostream& operator<<(std::ostream& os, const BooleanMatrix& matrix) {
    for (int i = 0; i < matrix.GetRows(); ++i) {
        os << matrix[i] << "\n";
    }
    return os;
}

std::istream& operator>>(std::istream& is, BooleanMatrix& matrix) {
    if (matrix.GetRows() > 0) {
        BooleanMatrix temp(matrix.GetRows(), matrix.GetCols(), false);
        for (int i = 0; i < temp.GetRows(); ++i) {
            if (!(is >> temp[i])) {
                return is;
            }
        }
        matrix.Swap(temp);
    }
    else {
        int rows = 0;
        int cols = 0;
        if (!(is >> rows >> cols) || rows <= 0 || cols <= 0) {
            return is;
        }
        BooleanMatrix temp(rows, cols, false);
        for (int i = 0; i < rows; ++i) {
            if (!(is >> temp[i])) {
                return is;
            }
        }
        matrix.Swap(temp);
    }
    return is;
}

BooleanVector BooleanMatrix::GetAllRowsDisjunction() const {
    if (GetRows() == 0) {
        return BooleanVector();
    }
    BooleanVector result(rows_[0]);
    for (int i = 1; i < GetRows(); ++i) {
        result |= rows_[i];
    }
    return result;
}

int BooleanMatrix::GetRowWeight(int row_index) const {
    assert(row_index >= 0 && row_index < GetRows());
    return rows_[row_index].GetWeight();
}

void BooleanMatrix::InvertBit(int row_index, int col_index) {
    assert(row_index >= 0 && row_index < GetRows());
    rows_[row_index].InvertBit(col_index);
}

void BooleanMatrix::SetBit(int row_index, int col_index, bool value) {
    assert(row_index >= 0 && row_index < GetRows());
    rows_[row_index].SetBit(col_index, value);
}

BooleanMatrix& BooleanMatrix::operator^=(const BooleanMatrix& other) {
    int min_rows = std::min(GetRows(), other.GetRows());
    for (int i = 0; i < min_rows; ++i) {
        rows_[i] ^= other.rows_[i];
    }
    return *this;
}

BooleanMatrix BooleanMatrix::operator~() const {
    BooleanMatrix result(*this);
    for (int i = 0; i < result.GetRows(); ++i) {
        result.rows_[i].Invert();
    }
    return result;
}

BooleanMatrix operator^(const BooleanMatrix& lhs, const BooleanMatrix& rhs) {
    BooleanMatrix result(lhs);
    result ^= rhs;
    return result;
}

void BooleanMatrix::InvertBits(int row_index, int col_index, int count) {
    assert(row_index >= 0 && row_index < GetRows());
    if (count <= 0 || col_index < 0 || col_index >= num_cols_) {
        return;
    }
    int end = std::min(num_cols_, col_index + count);
    for (int i = col_index; i < end; ++i) {
        rows_[row_index].InvertBit(i);
    }
}

void BooleanMatrix::SetBits(int row_index, int col_index, int count, bool value) {
    assert(row_index >= 0 && row_index < GetRows());
    rows_[row_index].SetBits(col_index, count, value);
}