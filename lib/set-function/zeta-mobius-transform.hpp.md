---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: lib/set-function/and-or-convolution.hpp
    title: lib/set-function/and-or-convolution.hpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"lib/set-function/zeta-mobius-transform.hpp\"\n#include <cassert>\n\
    #include <functional>\n#include <vector>\n\ntemplate <typename T, typename Op\
    \ = std::plus<T>>\nvoid superset_zeta_transform(std::vector<T>& f, Op op = Op{})\
    \ {\n    int n = f.size();\n    assert(n > 0 && (n & (n - 1)) == 0);\n    for\
    \ (int i = 1; i < n; i <<= 1) {\n        for (int j = 0; j < n; j++) {\n     \
    \       if ((j & i) == 0) {\n                f[j] = op(f[j], f[j | i]);\n    \
    \        }\n        }\n    }\n}\n\ntemplate <typename T, typename Op = std::minus<T>>\n\
    void superset_mobius_transform(std::vector<T>& f, Op op = Op{}) {\n    int n =\
    \ f.size();\n    assert((n & (n - 1)) == 0);\n    for (int i = 1; i < n; i <<=\
    \ 1) {\n        for (int j = 0; j < n; j++) {\n            if ((j & i) == 0) {\n\
    \                f[j] = op(f[j], f[j | i]);\n            }\n        }\n    }\n\
    }\n\ntemplate <typename T, typename Op = std::plus<T>>\nvoid subset_zeta_transform(std::vector<T>&\
    \ f, Op op = Op{}) {\n    int n = f.size();\n    assert((n & (n - 1)) == 0);\n\
    \    for (int i = 1; i < n; i <<= 1) {\n        for (int j = 0; j < n; j++) {\n\
    \            if ((j & i) == 0) {\n                f[j | i] = op(f[j | i], f[j]);\n\
    \            }\n        }\n    }\n}\n\ntemplate <typename T, typename Op = std::minus<T>>\n\
    void subset_mobius_transform(std::vector<T>& f, Op op = Op{}) {\n    int n = f.size();\n\
    \    assert((n & (n - 1)) == 0);\n    for (int i = 1; i < n; i <<= 1) {\n    \
    \    for (int j = 0; j < n; j++) {\n            if ((j & i) == 0) {\n        \
    \        f[j | i] = op(f[j | i], f[j]);\n            }\n        }\n    }\n}\n\n\
    template <typename T, typename Op = std::plus<T>>\nvoid multiple_zeta_transform(std::vector<T>&\
    \ f, const std::vector<int>& primes, Op op = Op{}) {\n    int n = f.size() - 1;\n\
    \    for (int p : primes) {\n        for (int i = n / p; i >= 1; --i) {\n    \
    \        f[i] = op(f[i], f[i * p]);\n        }\n    }\n}\n\ntemplate <typename\
    \ T, typename Op = std::minus<T>>\nvoid multiple_mobius_transform(std::vector<T>&\
    \ f, const std::vector<int>& primes, Op op = Op{}) {\n    int n = f.size() - 1;\n\
    \    for (int p : primes) {\n        for (int i = 1; i * p <= n; ++i) {\n    \
    \        f[i] = op(f[i], f[i * p]);\n        }\n    }\n}\n\ntemplate <typename\
    \ T, typename Op = std::plus<T>>\nvoid divisor_zeta_transform(std::vector<T>&\
    \ f, const std::vector<int>& primes, Op op = Op{}) {\n    int n = f.size() - 1;\n\
    \    for (int p : primes) {\n        for (int i = 1; i * p <= n; ++i) {\n    \
    \        f[i * p] = op(f[i * p], f[i]);\n        }\n    }\n}\n\ntemplate <typename\
    \ T, typename Op = std::minus<T>>\nvoid divisor_mobius_transform(std::vector<T>&\
    \ f, const std::vector<int>& primes, Op op = Op{}) {\n    int n = f.size() - 1;\n\
    \    for (int p : primes) {\n        for (int i = n / p; i >= 1; --i) {\n    \
    \        f[i * p] = op(f[i * p], f[i]);\n        }\n    }\n}\n"
  code: "#pragma once\n#include <cassert>\n#include <functional>\n#include <vector>\n\
    \ntemplate <typename T, typename Op = std::plus<T>>\nvoid superset_zeta_transform(std::vector<T>&\
    \ f, Op op = Op{}) {\n    int n = f.size();\n    assert(n > 0 && (n & (n - 1))\
    \ == 0);\n    for (int i = 1; i < n; i <<= 1) {\n        for (int j = 0; j < n;\
    \ j++) {\n            if ((j & i) == 0) {\n                f[j] = op(f[j], f[j\
    \ | i]);\n            }\n        }\n    }\n}\n\ntemplate <typename T, typename\
    \ Op = std::minus<T>>\nvoid superset_mobius_transform(std::vector<T>& f, Op op\
    \ = Op{}) {\n    int n = f.size();\n    assert((n & (n - 1)) == 0);\n    for (int\
    \ i = 1; i < n; i <<= 1) {\n        for (int j = 0; j < n; j++) {\n          \
    \  if ((j & i) == 0) {\n                f[j] = op(f[j], f[j | i]);\n         \
    \   }\n        }\n    }\n}\n\ntemplate <typename T, typename Op = std::plus<T>>\n\
    void subset_zeta_transform(std::vector<T>& f, Op op = Op{}) {\n    int n = f.size();\n\
    \    assert((n & (n - 1)) == 0);\n    for (int i = 1; i < n; i <<= 1) {\n    \
    \    for (int j = 0; j < n; j++) {\n            if ((j & i) == 0) {\n        \
    \        f[j | i] = op(f[j | i], f[j]);\n            }\n        }\n    }\n}\n\n\
    template <typename T, typename Op = std::minus<T>>\nvoid subset_mobius_transform(std::vector<T>&\
    \ f, Op op = Op{}) {\n    int n = f.size();\n    assert((n & (n - 1)) == 0);\n\
    \    for (int i = 1; i < n; i <<= 1) {\n        for (int j = 0; j < n; j++) {\n\
    \            if ((j & i) == 0) {\n                f[j | i] = op(f[j | i], f[j]);\n\
    \            }\n        }\n    }\n}\n\ntemplate <typename T, typename Op = std::plus<T>>\n\
    void multiple_zeta_transform(std::vector<T>& f, const std::vector<int>& primes,\
    \ Op op = Op{}) {\n    int n = f.size() - 1;\n    for (int p : primes) {\n   \
    \     for (int i = n / p; i >= 1; --i) {\n            f[i] = op(f[i], f[i * p]);\n\
    \        }\n    }\n}\n\ntemplate <typename T, typename Op = std::minus<T>>\nvoid\
    \ multiple_mobius_transform(std::vector<T>& f, const std::vector<int>& primes,\
    \ Op op = Op{}) {\n    int n = f.size() - 1;\n    for (int p : primes) {\n   \
    \     for (int i = 1; i * p <= n; ++i) {\n            f[i] = op(f[i], f[i * p]);\n\
    \        }\n    }\n}\n\ntemplate <typename T, typename Op = std::plus<T>>\nvoid\
    \ divisor_zeta_transform(std::vector<T>& f, const std::vector<int>& primes, Op\
    \ op = Op{}) {\n    int n = f.size() - 1;\n    for (int p : primes) {\n      \
    \  for (int i = 1; i * p <= n; ++i) {\n            f[i * p] = op(f[i * p], f[i]);\n\
    \        }\n    }\n}\n\ntemplate <typename T, typename Op = std::minus<T>>\nvoid\
    \ divisor_mobius_transform(std::vector<T>& f, const std::vector<int>& primes,\
    \ Op op = Op{}) {\n    int n = f.size() - 1;\n    for (int p : primes) {\n   \
    \     for (int i = n / p; i >= 1; --i) {\n            f[i * p] = op(f[i * p],\
    \ f[i]);\n        }\n    }\n}"
  dependsOn: []
  isVerificationFile: false
  path: lib/set-function/zeta-mobius-transform.hpp
  requiredBy:
  - lib/set-function/and-or-convolution.hpp
  timestamp: '2026-12-13 01:11:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: lib/set-function/zeta-mobius-transform.hpp
layout: document
redirect_from:
- /library/lib/set-function/zeta-mobius-transform.hpp
- /library/lib/set-function/zeta-mobius-transform.hpp.html
title: lib/set-function/zeta-mobius-transform.hpp
---
