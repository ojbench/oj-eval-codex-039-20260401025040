// Minimal headers for I/O and containers
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include "csr_matrix.hpp"

using namespace std;
using namespace sjtu;

/*
Expected I/O format for OJ is unspecified in README; implement a reasonable
driver to exercise required operations based on a simple custom format:

Format:
n m k          (rows, cols, initial nonzeros)
Then k lines: i j val
Then q operations:
q
Each op:
  type ...
Types:
  get i j            -> prints value
  set i j val        -> sets value
  mul t v0 v1 ...    -> multiply by vector length m, prints n numbers
  slice l r          -> prints submatrix dense form: rows (r-l) lines each m values
  dense              -> print dense matrix: n lines each m values

This flexible interface lets tests drive functionality.
*/

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    // Numeric-header format only
    size_t n, m, k;
    if (!(std::cin >> n >> m >> k)) return 0;
    sjtu::CSRMatrix<long long> A(n, m);
    for (size_t t = 0; t < k; ++t) {
        size_t i, j; long long v; std::cin >> i >> j >> v;
        A.set(i, j, v);
    }
    size_t q; if (!(std::cin >> q)) q = 0;
    while (q--) {
        std::string op; std::cin >> op;
        if (op == "get") {
            size_t i, j; std::cin >> i >> j;
            try { auto val = A.get(i, j); std::cout << val << "\n"; }
            catch (...) { std::cout << "ERR\n"; }
        } else if (op == "set") {
            size_t i, j; long long v; std::cin >> i >> j >> v;
            try { A.set(i, j, v); std::cout << "OK\n"; }
            catch (...) { std::cout << "ERR\n"; }
        } else if (op == "mul") {
            size_t tlen; std::cin >> tlen; std::vector<long long> vec(tlen);
            for (size_t i = 0; i < tlen; ++i) std::cin >> vec[i];
            try {
                auto res = A * vec;
                for (size_t i = 0; i < res.size(); ++i) {
                    if (i) std::cout << ' ';
                    std::cout << res[i];
                }
                std::cout << "\n";
            } catch (...) { std::cout << "ERR\n"; }
        } else if (op == "slice") {
            size_t l, r; std::cin >> l >> r;
            try {
                auto B = A.getRowSlice(l, r);
                auto dense = B.getMatrix();
                for (size_t i = 0; i < dense.size(); ++i) {
                    for (size_t j = 0; j < (size_t)B.getColSize(); ++j) {
                        if (j) std::cout << ' ';
                        std::cout << dense[i][j];
                    }
                    std::cout << "\n";
                }
            } catch (...) { std::cout << "ERR\n"; }
        } else if (op == "dense") {
            auto dense = A.getMatrix();
            for (size_t i = 0; i < dense.size(); ++i) {
                for (size_t j = 0; j < (size_t)A.getColSize(); ++j) {
                    if (j) std::cout << ' ';
                    std::cout << dense[i][j];
                }
                std::cout << "\n";
            }
        }
    }
    return 0;
}
