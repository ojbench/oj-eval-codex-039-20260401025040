#ifndef CSR_MATRIX_HPP
#define CSR_MATRIX_HPP

#include <vector>
#include <exception>

namespace sjtu {

class size_mismatch : public std::exception {
public:
    const char *what() const noexcept override {
        return "Size mismatch";
    }
};

class invalid_index : public std::exception {
public:
    const char *what() const noexcept override {
        return "Index out of range";
    }
};

// TODO: Implement a CSR matrix class
// You only need to implement the TODOs in this file
// DO NOT modify other parts of this file
// DO NOT include any additional headers
// DO NOT use STL other than std::vector

template <typename T>
class CSRMatrix {

private:
    // TODO: add your private member variables here
    size_t nrows;
    size_t ncols;
    std::vector<size_t> row_ptr;   // indptr
    std::vector<size_t> col_idx;   // indices
    std::vector<T> values;         // data
    
public:
    // Assignment operators are deleted
    CSRMatrix &operator=(const CSRMatrix &other) = delete;
    CSRMatrix &operator=(CSRMatrix &&other) = delete;

    // Constructor for empty matrix with dimensions
    // TODO: Initialize an empty CSR matrix with n rows and m columns
    CSRMatrix(size_t n, size_t m)
        : nrows(n), ncols(m), row_ptr(n + 1, 0), col_idx(), values() {}

    // Constructor with pre-built CSR components
    // TODO: Initialize CSR matrix from existing CSR format data, validate sizes
    CSRMatrix(size_t n, size_t m, size_t count,
        const std::vector<size_t> &indptr, 
        const std::vector<size_t> &indices,
        const std::vector<T> &data)
        : nrows(n), ncols(m), row_ptr(indptr), col_idx(indices), values(data) {
        if (row_ptr.size() != nrows + 1) throw invalid_index();
        if (col_idx.size() != count || values.size() != count) throw invalid_index();
        if (row_ptr.empty()) throw invalid_index();
        if (row_ptr[row_ptr.size() - 1] != count) throw invalid_index();
        // basic validation of ranges and non-decreasing row_ptr
        size_t prev = 0;
        for (size_t i = 0; i + 1 < row_ptr.size(); ++i) {
            if (row_ptr[i] > row_ptr[i + 1]) throw invalid_index();
        }
        for (size_t k = 0; k < col_idx.size(); ++k) {
            if (col_idx[k] >= ncols) throw invalid_index();
            if (k < prev) throw invalid_index();
        }
    }

    // Copy constructor
    CSRMatrix(const CSRMatrix &other) = default;

    // Move constructor
    CSRMatrix(CSRMatrix &&other) = default;

    // Constructor from dense matrix format (given as vector of vectors)
    // TODO: Convert dense matrix representation to CSR format
    CSRMatrix(size_t n, size_t m, const std::vector<std::vector<T>> &data)
        : nrows(n), ncols(m), row_ptr(n + 1, 0), col_idx(), values() {
        row_ptr[0] = 0;
        for (size_t i = 0; i < nrows; ++i) {
            size_t row_nnz = 0;
            const std::vector<T> &row = (i < data.size()) ? data[i] : std::vector<T>();
            for (size_t j = 0; j < ncols && j < row.size(); ++j) {
                if (!(row[j] == T())) { // push non-default
                    col_idx.push_back(j);
                    values.push_back(row[j]);
                    ++row_nnz;
                }
            }
            row_ptr[i + 1] = row_ptr[i] + row_nnz;
        }
    }

    // Destructor
    ~CSRMatrix() = default;

    // Get dimensions and non-zero count
    // TODO: Return the number of rows
    size_t getRowSize() const { return nrows; }

    // TODO: Return the number of columns
    size_t getColSize() const { return ncols; }

    // TODO: Return the count of non-zero elements
    size_t getNonZeroCount() const { return values.size(); }

    // Element access
    // TODO: Retrieve element at position (i,j)
    T get(size_t i, size_t j) const {
        if (i >= nrows || j >= ncols) throw invalid_index();
        size_t start = row_ptr[i];
        size_t end = row_ptr[i + 1];
        for (size_t k = start; k < end; ++k) {
            if (col_idx[k] == j) return values[k];
            if (col_idx[k] > j) break;
        }
        return T();
    }

    // TODO: Set element at position (i,j), updating CSR structure as needed
    void set(size_t i, size_t j, const T &value) {
        if (i >= nrows || j >= ncols) throw invalid_index();
        size_t start = row_ptr[i];
        size_t end = row_ptr[i + 1];

        // Try to find existing position or insertion point to keep columns ascending
        size_t pos = start;
        while (pos < end && col_idx[pos] < j) ++pos;
        if (pos < end && col_idx[pos] == j) {
            values[pos] = value;
            return;
        }
        // Insert new element at position pos
        col_idx.insert(col_idx.begin() + pos, j);
        values.insert(values.begin() + pos, value);
        for (size_t r = i + 1; r < row_ptr.size(); ++r) {
            ++row_ptr[r];
        }
    }

    // Access CSR components
    // TODO: Return the row pointer array
    const std::vector<size_t> &getIndptr() const { return row_ptr; }

    // TODO: Return the column indices array
    const std::vector<size_t> &getIndices() const { return col_idx; }

    // TODO: Return the data values array
    const std::vector<T> &getData() const { return values; }

    // Convert to dense matrix format
    // TODO: Convert CSR format to dense matrix representation
    std::vector<std::vector<T>> getMatrix() const {
        std::vector<std::vector<T>> dense(nrows, std::vector<T>(ncols, T()));
        for (size_t i = 0; i < nrows; ++i) {
            for (size_t k = row_ptr[i]; k < row_ptr[i + 1]; ++k) {
                dense[i][col_idx[k]] = values[k];
            }
        }
        return dense;
    }

    // Matrix-vector multiplication
    // TODO: Implement multiplication of this matrix with vector vec
    std::vector<T> operator*(const std::vector<T> &vec) const {
        if (vec.size() != ncols) throw size_mismatch();
        std::vector<T> res(nrows, T());
        for (size_t i = 0; i < nrows; ++i) {
            T sum = T();
            for (size_t k = row_ptr[i]; k < row_ptr[i + 1]; ++k) {
                sum = sum + values[k] * vec[col_idx[k]];
            }
            res[i] = sum;
        }
        return res;
    }

    // Row slicing
    // TODO: Extract submatrix containing rows [l,r)
    CSRMatrix getRowSlice(size_t l, size_t r) const {
        if (l > r || r > nrows) throw invalid_index();
        size_t new_n = r - l;
        CSRMatrix<T> sub(new_n, ncols);
        sub.row_ptr.resize(new_n + 1);
        size_t start = row_ptr[l];
        size_t end = row_ptr[r];
        size_t count = end - start;
        sub.col_idx.resize(count);
        sub.values.resize(count);
        for (size_t i = 0; i < new_n; ++i) {
            sub.row_ptr[i] = row_ptr[l + i] - start;
        }
        sub.row_ptr[new_n] = count;
        for (size_t k = 0; k < count; ++k) {
            sub.col_idx[k] = col_idx[start + k];
            sub.values[k]  = values[start + k];
        }
        return sub;
    }
};

}

#endif // CSR_MATRIX_HPP

