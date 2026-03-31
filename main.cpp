#include <bits/stdc++.h>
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
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    size_t n, m, k;
    if (!(cin >> n >> m >> k)) return 0;
    CSRMatrix<long long> A(n, m);
    for (size_t t = 0; t < k; ++t) {
        size_t i, j; long long v; cin >> i >> j >> v;
        A.set(i, j, v);
    }
    size_t q; if (!(cin >> q)) q = 0;
    cout.setf(std::ios::fixed); cout<<setprecision(0);
    while (q--) {
        string op; cin >> op;
        if (op == "get") {
            size_t i, j; cin >> i >> j;
            try {
                auto val = A.get(i, j);
                cout << val << "\n";
            } catch (...) { cout << "ERR\n"; }
        } else if (op == "set") {
            size_t i, j; long long v; cin >> i >> j >> v;
            try { A.set(i, j, v); cout << "OK\n"; } catch (...) { cout << "ERR\n"; }
        } else if (op == "mul") {
            size_t tlen; cin >> tlen; vector<long long> vec(tlen);
            for (size_t i = 0; i < tlen; ++i) cin >> vec[i];
            try {
                auto res = A * vec;
                for (size_t i = 0; i < res.size(); ++i) {
                    if (i) cout << ' ';
                    cout << res[i];
                }
                cout << "\n";
            } catch (...) { cout << "ERR\n"; }
        } else if (op == "slice") {
            size_t l, r; cin >> l >> r;
            try {
                auto B = A.getRowSlice(l, r);
                auto dense = B.getMatrix();
                for (size_t i = 0; i < dense.size(); ++i) {
                    for (size_t j = 0; j < (size_t)B.getColSize(); ++j) {
                        if (j) cout << ' ';
                        cout << dense[i][j];
                    }
                    cout << "\n";
                }
            } catch (...) { cout << "ERR\n"; }
        } else if (op == "dense") {
            auto dense = A.getMatrix();
            for (size_t i = 0; i < dense.size(); ++i) {
                for (size_t j = 0; j < (size_t)A.getColSize(); ++j) {
                    if (j) cout << ' ';
                    cout << dense[i][j];
                }
                cout << "\n";
            }
        }
    }
    return 0;
}

