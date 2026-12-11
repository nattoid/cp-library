---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    _deprecated_at_docs: docs/set-function/subset-convolution.md
    document_title: Subset Convolution
    links: []
  bundledCode: "#line 2 \"lib/set-function/subset-convolution.hpp\"\n\n#include <array>\n\
    #include <vector>\nusing namespace std;\n\ntemplate <typename mint, int _s>\n\
    struct SubsetConvolution {\n    using fps = array<mint, _s + 1>;\n    static constexpr\
    \ int s = _s;\n    vector<int> pc;\n\n    SubsetConvolution() : pc(1 << s) {\n\
    \        for (int i = 1; i < (1 << s); i++) pc[i] = pc[i - (i & -i)] + 1;\n  \
    \  }\n\n    void add(fps& l, const fps& r, int d) {\n        for (int i = 0; i\
    \ < d; ++i) l[i] += r[i];\n    }\n\n    void sub(fps& l, const fps& r, int d)\
    \ {\n        for (int i = d; i <= s; ++i) l[i] -= r[i];\n    }\n\n    void zeta(vector<fps>&\
    \ a) {\n        int n = a.size();\n        for (int w = 1; w < n; w *= 2) {\n\
    \            for (int k = 0; k < n; k += w * 2) {\n                for (int i\
    \ = 0; i < w; ++i) {\n                    add(a[k + w + i], a[k + i], pc[k + w\
    \ + i]);\n                }\n            }\n        }\n    }\n\n    void mobius(vector<fps>&\
    \ a) {\n        int n = a.size();\n        for (int w = n >> 1; w; w >>= 1) {\n\
    \            for (int k = 0; k < n; k += w * 2) {\n                for (int i\
    \ = 0; i < w; ++i) {\n                    sub(a[k + w + i], a[k + i], pc[k + w\
    \ + i]);\n                }\n            }\n        }\n    }\n\n    vector<fps>\
    \ lift(const vector<mint>& a) {\n        vector<fps> A(a.size());\n        for\
    \ (int i = 0; i < (int)a.size(); i++) {\n            fill(begin(A[i]), end(A[i]),\
    \ mint());\n            A[i][pc[i]] = a[i];\n        }\n        return A;\n  \
    \  }\n\n    vector<mint> unlift(const vector<fps>& A) {\n        vector<mint>\
    \ a(A.size());\n        for (int i = 0; i < (int)A.size(); i++) a[i] = A[i][pc[i]];\n\
    \        return a;\n    }\n\n    void prod(vector<fps>& A, const vector<fps>&\
    \ B) {\n        int n = A.size(), d = __builtin_ctz(n);\n        for (int i =\
    \ 0; i < n; i++) {\n            fps c{};\n            for (int j = 0; j <= d;\
    \ j++) {\n                for (int k = 0; k <= d - j; k++) {\n               \
    \     c[j + k] += A[i][j] * B[i][k];\n                }\n            }\n     \
    \       A[i].swap(c);\n        }\n    }\n\n    vector<mint> multiply(const vector<mint>&\
    \ a, const vector<mint>& b) {\n        vector<fps> A = lift(a), B = lift(b);\n\
    \        zeta(A), zeta(B);\n        prod(A, B);\n        mobius(A);\n        return\
    \ unlift(A);\n    }\n};\n\n/**\n * @brief Subset Convolution\n * @docs docs/set-function/subset-convolution.md\n\
    \ */\n"
  code: "#pragma once\n\n#include <array>\n#include <vector>\nusing namespace std;\n\
    \ntemplate <typename mint, int _s>\nstruct SubsetConvolution {\n    using fps\
    \ = array<mint, _s + 1>;\n    static constexpr int s = _s;\n    vector<int> pc;\n\
    \n    SubsetConvolution() : pc(1 << s) {\n        for (int i = 1; i < (1 << s);\
    \ i++) pc[i] = pc[i - (i & -i)] + 1;\n    }\n\n    void add(fps& l, const fps&\
    \ r, int d) {\n        for (int i = 0; i < d; ++i) l[i] += r[i];\n    }\n\n  \
    \  void sub(fps& l, const fps& r, int d) {\n        for (int i = d; i <= s; ++i)\
    \ l[i] -= r[i];\n    }\n\n    void zeta(vector<fps>& a) {\n        int n = a.size();\n\
    \        for (int w = 1; w < n; w *= 2) {\n            for (int k = 0; k < n;\
    \ k += w * 2) {\n                for (int i = 0; i < w; ++i) {\n             \
    \       add(a[k + w + i], a[k + i], pc[k + w + i]);\n                }\n     \
    \       }\n        }\n    }\n\n    void mobius(vector<fps>& a) {\n        int\
    \ n = a.size();\n        for (int w = n >> 1; w; w >>= 1) {\n            for (int\
    \ k = 0; k < n; k += w * 2) {\n                for (int i = 0; i < w; ++i) {\n\
    \                    sub(a[k + w + i], a[k + i], pc[k + w + i]);\n           \
    \     }\n            }\n        }\n    }\n\n    vector<fps> lift(const vector<mint>&\
    \ a) {\n        vector<fps> A(a.size());\n        for (int i = 0; i < (int)a.size();\
    \ i++) {\n            fill(begin(A[i]), end(A[i]), mint());\n            A[i][pc[i]]\
    \ = a[i];\n        }\n        return A;\n    }\n\n    vector<mint> unlift(const\
    \ vector<fps>& A) {\n        vector<mint> a(A.size());\n        for (int i = 0;\
    \ i < (int)A.size(); i++) a[i] = A[i][pc[i]];\n        return a;\n    }\n\n  \
    \  void prod(vector<fps>& A, const vector<fps>& B) {\n        int n = A.size(),\
    \ d = __builtin_ctz(n);\n        for (int i = 0; i < n; i++) {\n            fps\
    \ c{};\n            for (int j = 0; j <= d; j++) {\n                for (int k\
    \ = 0; k <= d - j; k++) {\n                    c[j + k] += A[i][j] * B[i][k];\n\
    \                }\n            }\n            A[i].swap(c);\n        }\n    }\n\
    \n    vector<mint> multiply(const vector<mint>& a, const vector<mint>& b) {\n\
    \        vector<fps> A = lift(a), B = lift(b);\n        zeta(A), zeta(B);\n  \
    \      prod(A, B);\n        mobius(A);\n        return unlift(A);\n    }\n};\n\
    \n/**\n * @brief Subset Convolution\n * @docs docs/set-function/subset-convolution.md\n\
    \ */"
  dependsOn: []
  isVerificationFile: false
  path: lib/set-function/subset-convolution.hpp
  requiredBy: []
  timestamp: '2026-12-11 16:08:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: lib/set-function/subset-convolution.hpp
layout: document
redirect_from:
- /library/lib/set-function/subset-convolution.hpp
- /library/lib/set-function/subset-convolution.hpp.html
title: Subset Convolution
---
