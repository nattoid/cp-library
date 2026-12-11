---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://github.com/nattoid/cp-library
  bundledCode: "#line 1 \"lib/template/template_head_ac.cpp\"\n// Library: https://github.com/nattoid/cp-library\n\
    // clang-format off\n#include <bits/stdc++.h>\n#include <atcoder/all>\n\n#pragma\
    \ region Template\nusing namespace std;\nusing namespace atcoder;\nusing mint\
    \ = atcoder::modint998244353;\n// using mint = atcoder::modint1000000007;\n//\
    \ using mint = atcoder::modint;\nusing vm = vector<mint>;\nusing vvm = vector<vm>;\n\
    using vvvm = vector<vvm>;\n\ntemplate <typename T, atcoder::internal::is_modint_t<T>*\
    \ = nullptr>\nT mpow(T x, long long n) {\n    if (n < 0) return x.inv().pow(-(n\
    \ + 1)) * x.inv();\n    return x.pow(n);\n}\n\ntemplate <typename T, atcoder::internal::is_modint_t<T>*\
    \ = nullptr>\nstd::istream& operator>>(std::istream& is, T& x) {\n    long long\
    \ v;\n    is >> v;\n    x = v;\n    return is;\n}\n\ntemplate <typename T, atcoder::internal::is_modint_t<T>*\
    \ = nullptr>\nstd::ostream& operator<<(std::ostream& os, const T& x) {\n    return\
    \ os << x.val();\n}\n"
  code: "// Library: https://github.com/nattoid/cp-library\n// clang-format off\n\
    #include <bits/stdc++.h>\n#include <atcoder/all>\n\n#pragma region Template\n\
    using namespace std;\nusing namespace atcoder;\nusing mint = atcoder::modint998244353;\n\
    // using mint = atcoder::modint1000000007;\n// using mint = atcoder::modint;\n\
    using vm = vector<mint>;\nusing vvm = vector<vm>;\nusing vvvm = vector<vvm>;\n\
    \ntemplate <typename T, atcoder::internal::is_modint_t<T>* = nullptr>\nT mpow(T\
    \ x, long long n) {\n    if (n < 0) return x.inv().pow(-(n + 1)) * x.inv();\n\
    \    return x.pow(n);\n}\n\ntemplate <typename T, atcoder::internal::is_modint_t<T>*\
    \ = nullptr>\nstd::istream& operator>>(std::istream& is, T& x) {\n    long long\
    \ v;\n    is >> v;\n    x = v;\n    return is;\n}\n\ntemplate <typename T, atcoder::internal::is_modint_t<T>*\
    \ = nullptr>\nstd::ostream& operator<<(std::ostream& os, const T& x) {\n    return\
    \ os << x.val();\n}"
  dependsOn: []
  isVerificationFile: false
  path: lib/template/template_head_ac.cpp
  requiredBy: []
  timestamp: '2026-12-11 16:08:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: lib/template/template_head_ac.cpp
layout: document
redirect_from:
- /library/lib/template/template_head_ac.cpp
- /library/lib/template/template_head_ac.cpp.html
title: lib/template/template_head_ac.cpp
---
