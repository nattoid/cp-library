// Library: https://github.com/nattoid/cp-library
// clang-format off
#include <bits/stdc++.h>
#include <atcoder/all>

#pragma region Template
using namespace std;
using namespace atcoder;
using mint = atcoder::modint998244353;
// using mint = atcoder::modint1000000007;
// using mint = atcoder::modint;
using vm = vector<mint>;
using vvm = vector<vm>;
using vvvm = vector<vvm>;

template <typename T, atcoder::internal::is_modint_t<T>* = nullptr>
T mpow(T x, long long n) {
    if (n < 0) return x.inv().pow(-(n + 1)) * x.inv();
    return x.pow(n);
}

template <typename T, atcoder::internal::is_modint_t<T>* = nullptr>
std::istream& operator>>(std::istream& is, T& x) {
    long long v;
    is >> v;
    x = v;
    return is;
}

template <typename T, atcoder::internal::is_modint_t<T>* = nullptr>
std::ostream& operator<<(std::ostream& os, const T& x) {
    return os << x.val();
}