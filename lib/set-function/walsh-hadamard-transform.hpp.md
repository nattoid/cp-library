---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"lib/set-function/walsh-hadamard-transform.hpp\"\n#include\
    \ <cassert>\n#include <type_traits>\n#include <vector>\n\ntemplate <typename T>\n\
    void walsh_hadamard_transform(std::vector<T>& f, bool inverse = false) {\n   \
    \ int n = f.size();\n    assert(n > 0 && (n & (n - 1)) == 0);\n    for (int i\
    \ = 1; i < n; i <<= 1) {\n        for (int j = 0; j < n; j++) {\n            if\
    \ ((j & i) == 0) {\n                T x = f[j], y = f[j | i];\n              \
    \  f[j] = x + y, f[j | i] = x - y;\n            }\n        }\n    }\n    if (inverse)\
    \ {\n        if constexpr (std::is_integral_v<T> || std::is_same_v<T, __int128>\
    \ ||\n                      std::is_same_v<T, unsigned __int128>) {\n        \
    \    for (auto& x : f) x /= n;\n        } else {\n            T invn = T(1) /\
    \ T(n);\n            for (auto& x : f) x *= invn;\n        }\n    }\n}\n\ntemplate\
    \ <typename T>\nstd::vector<T> xor_convolution(std::vector<T> a, std::vector<T>\
    \ b) {\n    assert(a.size() == b.size());\n    walsh_hadamard_transform(a);\n\
    \    walsh_hadamard_transform(b);\n    for (int i = 0; i < (int)a.size(); i++)\
    \ a[i] *= b[i];\n    walsh_hadamard_transform(a, true);\n    return a;\n}\n"
  code: "#pragma once\n#include <cassert>\n#include <type_traits>\n#include <vector>\n\
    \ntemplate <typename T>\nvoid walsh_hadamard_transform(std::vector<T>& f, bool\
    \ inverse = false) {\n    int n = f.size();\n    assert(n > 0 && (n & (n - 1))\
    \ == 0);\n    for (int i = 1; i < n; i <<= 1) {\n        for (int j = 0; j < n;\
    \ j++) {\n            if ((j & i) == 0) {\n                T x = f[j], y = f[j\
    \ | i];\n                f[j] = x + y, f[j | i] = x - y;\n            }\n    \
    \    }\n    }\n    if (inverse) {\n        if constexpr (std::is_integral_v<T>\
    \ || std::is_same_v<T, __int128> ||\n                      std::is_same_v<T, unsigned\
    \ __int128>) {\n            for (auto& x : f) x /= n;\n        } else {\n    \
    \        T invn = T(1) / T(n);\n            for (auto& x : f) x *= invn;\n   \
    \     }\n    }\n}\n\ntemplate <typename T>\nstd::vector<T> xor_convolution(std::vector<T>\
    \ a, std::vector<T> b) {\n    assert(a.size() == b.size());\n    walsh_hadamard_transform(a);\n\
    \    walsh_hadamard_transform(b);\n    for (int i = 0; i < (int)a.size(); i++)\
    \ a[i] *= b[i];\n    walsh_hadamard_transform(a, true);\n    return a;\n}"
  dependsOn: []
  isVerificationFile: false
  path: lib/set-function/walsh-hadamard-transform.hpp
  requiredBy: []
  timestamp: '2026-12-13 01:11:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: lib/set-function/walsh-hadamard-transform.hpp
layout: document
redirect_from:
- /library/lib/set-function/walsh-hadamard-transform.hpp
- /library/lib/set-function/walsh-hadamard-transform.hpp.html
title: lib/set-function/walsh-hadamard-transform.hpp
---
