---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: lib/set-function/zeta-mobius-transform.hpp
    title: lib/set-function/zeta-mobius-transform.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"lib/set-function/and-or-convolution.hpp\"\n#include <cassert>\n\
    #include <vector>\n\n#line 3 \"lib/set-function/zeta-mobius-transform.hpp\"\n\
    #include <functional>\n#line 5 \"lib/set-function/zeta-mobius-transform.hpp\"\n\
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
    \ f[i]);\n        }\n    }\n}\n#line 6 \"lib/set-function/and-or-convolution.hpp\"\
    \n\ntemplate <typename T>\nstd::vector<T> or_convolution(std::vector<T> a, std::vector<T>\
    \ b) {\n    assert(a.size() == b.size());\n    subset_zeta_transform(a);\n   \
    \ subset_zeta_transform(b);\n    for (int i = 0; i < (int)a.size(); i++) a[i]\
    \ *= b[i];\n    subset_mobius_transform(a);\n    return a;\n}\n\ntemplate <typename\
    \ T>\nstd::vector<T> and_convolution(std::vector<T> a, std::vector<T> b) {\n \
    \   assert(a.size() == b.size());\n    superset_zeta_transform(a);\n    superset_zeta_transform(b);\n\
    \    for (int i = 0; i < (int)a.size(); i++) a[i] *= b[i];\n    superset_mobius_transform(a);\n\
    \    return a;\n}\n"
  code: "#pragma once\n#include <cassert>\n#include <vector>\n\n#include \"zeta-mobius-transform.hpp\"\
    \n\ntemplate <typename T>\nstd::vector<T> or_convolution(std::vector<T> a, std::vector<T>\
    \ b) {\n    assert(a.size() == b.size());\n    subset_zeta_transform(a);\n   \
    \ subset_zeta_transform(b);\n    for (int i = 0; i < (int)a.size(); i++) a[i]\
    \ *= b[i];\n    subset_mobius_transform(a);\n    return a;\n}\n\ntemplate <typename\
    \ T>\nstd::vector<T> and_convolution(std::vector<T> a, std::vector<T> b) {\n \
    \   assert(a.size() == b.size());\n    superset_zeta_transform(a);\n    superset_zeta_transform(b);\n\
    \    for (int i = 0; i < (int)a.size(); i++) a[i] *= b[i];\n    superset_mobius_transform(a);\n\
    \    return a;\n}"
  dependsOn:
  - lib/set-function/zeta-mobius-transform.hpp
  isVerificationFile: false
  path: lib/set-function/and-or-convolution.hpp
  requiredBy: []
  timestamp: '2026-12-13 01:11:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: lib/set-function/and-or-convolution.hpp
layout: document
redirect_from:
- /library/lib/set-function/and-or-convolution.hpp
- /library/lib/set-function/and-or-convolution.hpp.html
title: lib/set-function/and-or-convolution.hpp
---
