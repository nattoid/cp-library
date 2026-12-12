#pragma once
#include <cassert>
#include <type_traits>
#include <vector>

template <typename T>
void walsh_hadamard_transform(std::vector<T>& f, bool inverse = false) {
    int n = f.size();
    assert(n > 0 && (n & (n - 1)) == 0);
    for (int i = 1; i < n; i <<= 1) {
        for (int j = 0; j < n; j++) {
            if ((j & i) == 0) {
                T x = f[j], y = f[j | i];
                f[j] = x + y, f[j | i] = x - y;
            }
        }
    }
    if (inverse) {
        if constexpr (std::is_integral_v<T> || std::is_same_v<T, __int128> ||
                      std::is_same_v<T, unsigned __int128>) {
            for (auto& x : f) x /= n;
        } else {
            T invn = T(1) / T(n);
            for (auto& x : f) x *= invn;
        }
    }
}

template <typename T>
std::vector<T> xor_convolution(std::vector<T> a, std::vector<T> b) {
    assert(a.size() == b.size());
    walsh_hadamard_transform(a);
    walsh_hadamard_transform(b);
    for (int i = 0; i < (int)a.size(); i++) a[i] *= b[i];
    walsh_hadamard_transform(a, true);
    return a;
}