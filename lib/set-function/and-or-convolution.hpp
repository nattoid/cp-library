#pragma once
#include <cassert>
#include <vector>

#include "zeta-mobius-transform.hpp"

template <typename T>
std::vector<T> or_convolution(std::vector<T> a, std::vector<T> b) {
    assert(a.size() == b.size());
    subset_zeta_transform(a);
    subset_zeta_transform(b);
    for (int i = 0; i < (int)a.size(); i++) a[i] *= b[i];
    subset_mobius_transform(a);
    return a;
}

template <typename T>
std::vector<T> and_convolution(std::vector<T> a, std::vector<T> b) {
    assert(a.size() == b.size());
    superset_zeta_transform(a);
    superset_zeta_transform(b);
    for (int i = 0; i < (int)a.size(); i++) a[i] *= b[i];
    superset_mobius_transform(a);
    return a;
}