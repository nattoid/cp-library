---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: lib/set-function/exp-of-set-power-series.hpp
    title: "\u96C6\u5408\u51AA\u7D1A\u6570\u306E exp"
  - icon: ':warning:'
    path: lib/set-function/polynomial-composite-set-power-series.hpp
    title: "\u96C6\u5408\u51AA\u7D1A\u6570\u306E\u5408\u6210"
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"lib/set-function/set-power-series.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <bit>\n#include <cassert>\n#include <utility>\n#include\
    \ <vector>\n\ntemplate <typename mint, int s>\nstruct SetPowerSeries {\n    static_assert(0\
    \ <= s && s <= 30);\n    using fps = std::array<mint, s + 1>;\n\n   private:\n\
    \    static const std::vector<int>& get_pc() {\n        static const std::vector<int>\
    \ pc = [] {\n            std::vector<int> res(1 << s);\n            for (int i\
    \ = 1; i < (1 << s); i++) res[i] = res[i - (i & -i)] + 1;\n            return\
    \ res;\n        }();\n        return pc;\n    }\n\n    static const std::array<mint,\
    \ s + 1>& get_inv() {\n        static const std::array<mint, s + 1> inv_i = []\
    \ {\n            std::array<mint, s + 1> res{};\n            if constexpr (s >=\
    \ 1) res[1] = 1;\n            for (int i = 2; i <= s; i++) res[i] = mint(i).inv();\n\
    \            return res;\n        }();\n        return inv_i;\n    }\n\n    static\
    \ void zeta(std::vector<fps>& a, int d) {\n        const auto& pc = get_pc();\n\
    \        int n = 1 << d;\n        for (int w = 1; w < n; w <<= 1) {\n        \
    \    for (int k = 0; k < n; k += w << 1) {\n                for (int i = 0; i\
    \ < w; ++i) {\n                    int lim = pc[k + w + i];\n                \
    \    for (int j = 0; j < lim; ++j) {\n                        a[k + w + i][j]\
    \ += a[k + i][j];\n                    }\n                }\n            }\n \
    \       }\n    }\n\n    static void mobius(std::vector<fps>& a, int d) {\n   \
    \     const auto& pc = get_pc();\n        int n = 1 << d;\n        for (int w\
    \ = n >> 1; w; w >>= 1) {\n            for (int k = 0; k < n; k += w << 1) {\n\
    \                for (int i = 0; i < w; ++i) {\n                    for (int j\
    \ = pc[k + w + i]; j <= d; ++j) {\n                        a[k + w + i][j] -=\
    \ a[k + i][j];\n                    }\n                }\n            }\n    \
    \    }\n    }\n\n   public:\n    // \u30BC\u30FC\u30BF\u7A7A\u9593\u4E0A\u306E\
    \u5143\u3092\u8868\u3059\u30E9\u30C3\u30D1\u30FC\u578B\n    struct Zeta {\n  \
    \      std::vector<fps> data;\n        int d = 0;\n\n        Zeta() : data(1),\
    \ d(0) {\n        }\n        explicit Zeta(int _d) : data(1 << _d), d(_d) {\n\
    \        }\n\n        Zeta& operator+=(const Zeta& r) {\n            assert(d\
    \ == r.d);\n            for (int i = 0; i < (1 << d); i++) {\n               \
    \ for (int j = 0; j <= d; j++) data[i][j] += r.data[i][j];\n            }\n  \
    \          return *this;\n        }\n\n        Zeta& operator-=(const Zeta& r)\
    \ {\n            assert(d == r.d);\n            for (int i = 0; i < (1 << d);\
    \ i++) {\n                for (int j = 0; j <= d; j++) data[i][j] -= r.data[i][j];\n\
    \            }\n            return *this;\n        }\n\n        Zeta& operator*=(const\
    \ Zeta& r) {\n            assert(d == r.d);\n            for (int i = 0; i < (1\
    \ << d); i++) {\n                fps c{};\n                for (int j = 0; j <=\
    \ d; j++) {\n                    for (int k = 0; k <= d - j; k++) {\n        \
    \                c[j + k] += data[i][j] * r.data[i][k];\n                    }\n\
    \                }\n                data[i] = c;\n            }\n            return\
    \ *this;\n        }\n\n        Zeta& operator/=(const Zeta& r) {\n           \
    \ assert(d == r.d);\n            assert(r.data[0][0] != 0);\n            mint\
    \ inv_f0 = r.data[0][0].inv();\n            for (int i = 0; i < (1 << d); i++)\
    \ {\n                const fps& f = r.data[i];\n                fps g{};\n   \
    \             for (int j = 0; j <= d; j++) {\n                    mint sum = 0;\n\
    \                    for (int k = 1; k <= j; k++) sum += f[k] * g[j - k];\n  \
    \                  g[j] = (data[i][j] - sum) * inv_f0;\n                }\n  \
    \              data[i] = g;\n            }\n            return *this;\n      \
    \  }\n\n        friend Zeta operator+(Zeta l, const Zeta& r) {\n            return\
    \ l += r;\n        }\n        friend Zeta operator-(Zeta l, const Zeta& r) {\n\
    \            return l -= r;\n        }\n        friend Zeta operator*(Zeta l,\
    \ const Zeta& r) {\n            return l *= r;\n        }\n        friend Zeta\
    \ operator/(Zeta l, const Zeta& r) {\n            return l /= r;\n        }\n\n\
    \        Zeta operator-() const {\n            Zeta res = *this;\n           \
    \ for (int i = 0; i < (1 << d); i++) {\n                for (int j = 0; j <= d;\
    \ j++) res.data[i][j] = -res.data[i][j];\n            }\n            return res;\n\
    \        }\n\n        // \u5B9A\u6570\u3068\u306E\u52A0\u6E1B\u7B97\uFF081 - A\
    \ \u306A\u3069\u3092\u76F4\u63A5\u66F8\u3051\u308B\u3088\u3046\u306B\u3059\u308B\
    \uFF09\n        Zeta& operator+=(mint c) {\n            for (int i = 0; i < (1\
    \ << d); i++) data[i][0] += c;\n            return *this;\n        }\n       \
    \ Zeta& operator-=(mint c) {\n            for (int i = 0; i < (1 << d); i++) data[i][0]\
    \ -= c;\n            return *this;\n        }\n        friend Zeta operator+(Zeta\
    \ l, mint c) {\n            return l += c;\n        }\n        friend Zeta operator+(mint\
    \ c, Zeta r) {\n            return r += c;\n        }\n        friend Zeta operator-(Zeta\
    \ l, mint c) {\n            return l -= c;\n        }\n        friend Zeta operator-(mint\
    \ c, Zeta r) {\n            for (int i = 0; i < (1 << r.d); i++) {\n         \
    \       r.data[i][0] = c - r.data[i][0];\n                for (int j = 1; j <=\
    \ r.d; j++) r.data[i][j] = -r.data[i][j];\n            }\n            return r;\n\
    \        }\n\n        // \u30B9\u30AB\u30E9\u30FC\u500D\u30FB\u9664\u7B97\n  \
    \      Zeta& operator*=(mint c) {\n            for (int i = 0; i < (1 << d); i++)\
    \ {\n                for (int j = 0; j <= d; j++) data[i][j] *= c;\n         \
    \   }\n            return *this;\n        }\n        Zeta& operator/=(mint c)\
    \ {\n            return *this *= c.inv();\n        }\n        friend Zeta operator*(Zeta\
    \ l, mint c) {\n            return l *= c;\n        }\n        friend Zeta operator*(mint\
    \ c, Zeta r) {\n            return r *= c;\n        }\n        friend Zeta operator/(Zeta\
    \ l, mint c) {\n            return l /= c;\n        }\n        friend Zeta operator/(mint\
    \ c, Zeta r) {\n            return inv(std::move(r)) * c;\n        }\n    };\n\
    \n    // \u5143\u306E\u7A7A\u9593 -> \u30BC\u30FC\u30BF\u7A7A\u9593\n    static\
    \ Zeta to_zeta(const std::vector<mint>& a) {\n        assert(!a.empty() && std::has_single_bit(a.size()));\n\
    \        int d = std::countr_zero(a.size());\n        assert(d <= s);\n      \
    \  const auto& pc = get_pc();\n        Zeta res(d);\n        for (int i = 0; i\
    \ < (1 << d); i++) res.data[i][pc[i]] = a[i];\n        zeta(res.data, d);\n  \
    \      return res;\n    }\n\n    // \u30BC\u30FC\u30BF\u7A7A\u9593 -> \u5143\u306E\
    \u7A7A\u9593\uFF08\u53F3\u8FBA\u5024\u7248\uFF1A\u30D0\u30C3\u30D5\u30A1\u3092\
    \u518D\u5229\u7528\uFF09\n    static std::vector<mint> from_zeta(Zeta&& z) {\n\
    \        const auto& pc = get_pc();\n        mobius(z.data, z.d);\n        std::vector<mint>\
    \ res(1 << z.d);\n        for (int i = 0; i < (1 << z.d); i++) res[i] = z.data[i][pc[i]];\n\
    \        return res;\n    }\n\n    // \u30BC\u30FC\u30BF\u7A7A\u9593 -> \u5143\
    \u306E\u7A7A\u9593\uFF08\u5DE6\u8FBA\u5024\u7248\uFF1A\u5143\u306E Zeta \u3092\
    \u7834\u58CA\u3057\u306A\u3044\uFF09\n    static std::vector<mint> from_zeta(const\
    \ Zeta& z) {\n        Zeta tmp = z;\n        return from_zeta(std::move(tmp));\n\
    \    }\n\n    // \u30BC\u30FC\u30BF\u7A7A\u9593\u4E0A\u306E\u5404\u70B9\u591A\u9805\
    \u5F0F\u6F14\u7B97\u30D8\u30EB\u30D1\u30FC\n    template <typename Op>\n    static\
    \ Zeta apply_op(Zeta z, Op op) {\n        for (int i = 0; i < (1 << z.d); i++)\
    \ {\n            z.data[i] = op(z.data[i], z.d);\n        }\n        return z;\n\
    \    }\n\n    // --- \u30BC\u30FC\u30BF\u7A7A\u9593\u4E0A\u306E\u6F14\u7B97\u7FA4\
    \ ---\n\n    static Zeta inv(Zeta z) {\n        return apply_op(std::move(z),\
    \ [](const fps& f, int d) {\n            assert(f[0] != 0);\n            fps g{};\n\
    \            g[0] = f[0].inv();\n            for (int i = 1; i <= d; i++) {\n\
    \                mint sum = 0;\n                for (int j = 1; j <= i; j++) sum\
    \ += f[j] * g[i - j];\n                g[i] = -sum * g[0];\n            }\n  \
    \          return g;\n        });\n    }\n\n    static Zeta log(Zeta z) {\n  \
    \      const auto& inv_i = get_inv();\n        return apply_op(std::move(z), [&inv_i](const\
    \ fps& f, int d) {\n            assert(f[0] == 1);\n            fps g{};\n   \
    \         for (int i = 1; i <= d; i++) {\n                mint sum = 0;\n    \
    \            for (int j = 1; j < i; j++) sum += mint(i - j) * f[j] * g[i - j];\n\
    \                g[i] = f[i] - sum * inv_i[i];\n            }\n            return\
    \ g;\n        });\n    }\n\n    static Zeta exp(Zeta z) {\n        const auto&\
    \ inv_i = get_inv();\n        return apply_op(std::move(z), [&inv_i](const fps&\
    \ f, int d) {\n            assert(f[0] == 0);\n            fps g{};\n        \
    \    g[0] = 1;\n            for (int i = 1; i <= d; i++) {\n                mint\
    \ sum = 0;\n                for (int j = 1; j <= i; j++) sum += mint(j) * f[j]\
    \ * g[i - j];\n                g[i] = sum * inv_i[i];\n            }\n       \
    \     return g;\n        });\n    }\n\n    static Zeta pow(Zeta z, long long k)\
    \ {\n        assert(k >= 0);\n        if (k == 0) {\n            Zeta res(z.d);\n\
    \            for (int i = 0; i < (1 << z.d); i++) res.data[i][0] = 1;\n      \
    \      return res;\n        }\n        const auto& inv_i = get_inv();\n      \
    \  return apply_op(std::move(z), [&inv_i, k](const fps& f, int d) {\n        \
    \    fps g{};\n            int ord = 0;\n            while (ord <= d && f[ord]\
    \ == 0) ord++;\n            if (ord > d || ord > d / k) return g;\n\n        \
    \    mint c = f[ord];\n            mint inv_c = c.inv();\n            mint ck\
    \ = 1;\n            {\n                mint base = c;\n                long long\
    \ e = k;\n                while (e > 0) {\n                    if (e & 1) ck *=\
    \ base;\n                    base *= base;\n                    e >>= 1;\n   \
    \             }\n            }\n\n            int max_deg = d - ord * k;\n   \
    \         fps h{};\n            for (int i = 1; i <= max_deg; i++) h[i] = f[ord\
    \ + i] * inv_c;\n\n            fps p{};\n            p[0] = 1;\n            mint\
    \ mk = mint(k);\n            for (int i = 1; i <= max_deg; i++) {\n          \
    \      mint sum = 0;\n                for (int j = 1; j <= i; j++) {\n       \
    \             sum += (mk * j - (i - j)) * h[j] * p[i - j];\n                }\n\
    \                p[i] = sum * inv_i[i];\n            }\n\n            for (int\
    \ i = 0; i <= max_deg; i++) g[ord * k + i] = p[i] * ck;\n            return g;\n\
    \        });\n    }\n\n    static Zeta sqrt(Zeta z) {\n        const auto& inv_i\
    \ = get_inv();\n        mint inv2 = inv_i[2];\n        return apply_op(std::move(z),\
    \ [inv2](const fps& f, int d) {\n            assert(f[0] == 1);\n            fps\
    \ g{};\n            g[0] = 1;\n            for (int i = 1; i <= d; i++) {\n  \
    \              mint sum = 0;\n                for (int j = 1; j < i; j++) sum\
    \ += g[j] * g[i - j];\n                g[i] = (f[i] - sum) * inv2;\n         \
    \   }\n            return g;\n        });\n    }\n\n    static std::pair<Zeta,\
    \ Zeta> sin_cos(Zeta z) {\n        const auto& inv_i = get_inv();\n        int\
    \ d = z.d;\n        Zeta c(d);\n        for (int idx = 0; idx < (1 << d); idx++)\
    \ {\n            fps f = z.data[idx];\n            fps& s_poly = z.data[idx];\
    \  // z \u306E\u30D0\u30C3\u30D5\u30A1\u3092 sin \u7528\u306B\u518D\u5229\u7528\
    \n            fps& c_poly = c.data[idx];\n            assert(f[0] == 0);\n   \
    \         s_poly.fill(mint(0));\n            c_poly[0] = 1;\n            for (int\
    \ i = 1; i <= d; i++) {\n                mint sum_s = 0, sum_c = 0;\n        \
    \        for (int j = 1; j <= i; j++) {\n                    sum_s += mint(j)\
    \ * f[j] * c_poly[i - j];\n                    sum_c += mint(j) * f[j] * s_poly[i\
    \ - j];\n                }\n                s_poly[i] = sum_s * inv_i[i];\n  \
    \              c_poly[i] = -sum_c * inv_i[i];\n            }\n        }\n    \
    \    return {std::move(z), std::move(c)};\n    }\n\n    static Zeta zero(int d)\
    \ {\n        assert(0 <= d && d <= s);\n        return Zeta(d);\n    }\n\n   \
    \ static Zeta one(int d) {\n        assert(0 <= d && d <= s);\n        Zeta res(d);\n\
    \        for (int i = 0; i < (1 << d); i++) res.data[i][0] = 1;\n        return\
    \ res;\n    }\n    // --- \u5F93\u6765\u306E std::vector<mint> \u5165\u51FA\u529B\
    \u30E9\u30C3\u30D1\u30FC ---\n\n    static std::vector<mint> multiply(const std::vector<mint>&\
    \ a, const std::vector<mint>& b) {\n        assert(a.size() == b.size());\n  \
    \      return from_zeta(to_zeta(a) * to_zeta(b));\n    }\n    static std::vector<mint>\
    \ inv(const std::vector<mint>& a) {\n        return from_zeta(inv(to_zeta(a)));\n\
    \    }\n    static std::vector<mint> divide(const std::vector<mint>& a, const\
    \ std::vector<mint>& b) {\n        assert(a.size() == b.size());\n        return\
    \ from_zeta(to_zeta(a) / to_zeta(b));\n    }\n    static std::vector<mint> log(const\
    \ std::vector<mint>& a) {\n        return from_zeta(log(to_zeta(a)));\n    }\n\
    \    static std::vector<mint> exp(const std::vector<mint>& a) {\n        return\
    \ from_zeta(exp(to_zeta(a)));\n    }\n    static std::vector<mint> pow(const std::vector<mint>&\
    \ a, long long k) {\n        return from_zeta(pow(to_zeta(a), k));\n    }\n  \
    \  static std::vector<mint> sqrt(const std::vector<mint>& a) {\n        return\
    \ from_zeta(sqrt(to_zeta(a)));\n    }\n    static std::pair<std::vector<mint>,\
    \ std::vector<mint>> sin_cos(const std::vector<mint>& a) {\n        auto [sz,\
    \ cz] = sin_cos(to_zeta(a));\n        return {from_zeta(std::move(sz)), from_zeta(std::move(cz))};\n\
    \    }\n};\n"
  code: "#pragma once\n#include <algorithm>\n#include <array>\n#include <bit>\n#include\
    \ <cassert>\n#include <utility>\n#include <vector>\n\ntemplate <typename mint,\
    \ int s>\nstruct SetPowerSeries {\n    static_assert(0 <= s && s <= 30);\n   \
    \ using fps = std::array<mint, s + 1>;\n\n   private:\n    static const std::vector<int>&\
    \ get_pc() {\n        static const std::vector<int> pc = [] {\n            std::vector<int>\
    \ res(1 << s);\n            for (int i = 1; i < (1 << s); i++) res[i] = res[i\
    \ - (i & -i)] + 1;\n            return res;\n        }();\n        return pc;\n\
    \    }\n\n    static const std::array<mint, s + 1>& get_inv() {\n        static\
    \ const std::array<mint, s + 1> inv_i = [] {\n            std::array<mint, s +\
    \ 1> res{};\n            if constexpr (s >= 1) res[1] = 1;\n            for (int\
    \ i = 2; i <= s; i++) res[i] = mint(i).inv();\n            return res;\n     \
    \   }();\n        return inv_i;\n    }\n\n    static void zeta(std::vector<fps>&\
    \ a, int d) {\n        const auto& pc = get_pc();\n        int n = 1 << d;\n \
    \       for (int w = 1; w < n; w <<= 1) {\n            for (int k = 0; k < n;\
    \ k += w << 1) {\n                for (int i = 0; i < w; ++i) {\n            \
    \        int lim = pc[k + w + i];\n                    for (int j = 0; j < lim;\
    \ ++j) {\n                        a[k + w + i][j] += a[k + i][j];\n          \
    \          }\n                }\n            }\n        }\n    }\n\n    static\
    \ void mobius(std::vector<fps>& a, int d) {\n        const auto& pc = get_pc();\n\
    \        int n = 1 << d;\n        for (int w = n >> 1; w; w >>= 1) {\n       \
    \     for (int k = 0; k < n; k += w << 1) {\n                for (int i = 0; i\
    \ < w; ++i) {\n                    for (int j = pc[k + w + i]; j <= d; ++j) {\n\
    \                        a[k + w + i][j] -= a[k + i][j];\n                   \
    \ }\n                }\n            }\n        }\n    }\n\n   public:\n    //\
    \ \u30BC\u30FC\u30BF\u7A7A\u9593\u4E0A\u306E\u5143\u3092\u8868\u3059\u30E9\u30C3\
    \u30D1\u30FC\u578B\n    struct Zeta {\n        std::vector<fps> data;\n      \
    \  int d = 0;\n\n        Zeta() : data(1), d(0) {\n        }\n        explicit\
    \ Zeta(int _d) : data(1 << _d), d(_d) {\n        }\n\n        Zeta& operator+=(const\
    \ Zeta& r) {\n            assert(d == r.d);\n            for (int i = 0; i < (1\
    \ << d); i++) {\n                for (int j = 0; j <= d; j++) data[i][j] += r.data[i][j];\n\
    \            }\n            return *this;\n        }\n\n        Zeta& operator-=(const\
    \ Zeta& r) {\n            assert(d == r.d);\n            for (int i = 0; i < (1\
    \ << d); i++) {\n                for (int j = 0; j <= d; j++) data[i][j] -= r.data[i][j];\n\
    \            }\n            return *this;\n        }\n\n        Zeta& operator*=(const\
    \ Zeta& r) {\n            assert(d == r.d);\n            for (int i = 0; i < (1\
    \ << d); i++) {\n                fps c{};\n                for (int j = 0; j <=\
    \ d; j++) {\n                    for (int k = 0; k <= d - j; k++) {\n        \
    \                c[j + k] += data[i][j] * r.data[i][k];\n                    }\n\
    \                }\n                data[i] = c;\n            }\n            return\
    \ *this;\n        }\n\n        Zeta& operator/=(const Zeta& r) {\n           \
    \ assert(d == r.d);\n            assert(r.data[0][0] != 0);\n            mint\
    \ inv_f0 = r.data[0][0].inv();\n            for (int i = 0; i < (1 << d); i++)\
    \ {\n                const fps& f = r.data[i];\n                fps g{};\n   \
    \             for (int j = 0; j <= d; j++) {\n                    mint sum = 0;\n\
    \                    for (int k = 1; k <= j; k++) sum += f[k] * g[j - k];\n  \
    \                  g[j] = (data[i][j] - sum) * inv_f0;\n                }\n  \
    \              data[i] = g;\n            }\n            return *this;\n      \
    \  }\n\n        friend Zeta operator+(Zeta l, const Zeta& r) {\n            return\
    \ l += r;\n        }\n        friend Zeta operator-(Zeta l, const Zeta& r) {\n\
    \            return l -= r;\n        }\n        friend Zeta operator*(Zeta l,\
    \ const Zeta& r) {\n            return l *= r;\n        }\n        friend Zeta\
    \ operator/(Zeta l, const Zeta& r) {\n            return l /= r;\n        }\n\n\
    \        Zeta operator-() const {\n            Zeta res = *this;\n           \
    \ for (int i = 0; i < (1 << d); i++) {\n                for (int j = 0; j <= d;\
    \ j++) res.data[i][j] = -res.data[i][j];\n            }\n            return res;\n\
    \        }\n\n        // \u5B9A\u6570\u3068\u306E\u52A0\u6E1B\u7B97\uFF081 - A\
    \ \u306A\u3069\u3092\u76F4\u63A5\u66F8\u3051\u308B\u3088\u3046\u306B\u3059\u308B\
    \uFF09\n        Zeta& operator+=(mint c) {\n            for (int i = 0; i < (1\
    \ << d); i++) data[i][0] += c;\n            return *this;\n        }\n       \
    \ Zeta& operator-=(mint c) {\n            for (int i = 0; i < (1 << d); i++) data[i][0]\
    \ -= c;\n            return *this;\n        }\n        friend Zeta operator+(Zeta\
    \ l, mint c) {\n            return l += c;\n        }\n        friend Zeta operator+(mint\
    \ c, Zeta r) {\n            return r += c;\n        }\n        friend Zeta operator-(Zeta\
    \ l, mint c) {\n            return l -= c;\n        }\n        friend Zeta operator-(mint\
    \ c, Zeta r) {\n            for (int i = 0; i < (1 << r.d); i++) {\n         \
    \       r.data[i][0] = c - r.data[i][0];\n                for (int j = 1; j <=\
    \ r.d; j++) r.data[i][j] = -r.data[i][j];\n            }\n            return r;\n\
    \        }\n\n        // \u30B9\u30AB\u30E9\u30FC\u500D\u30FB\u9664\u7B97\n  \
    \      Zeta& operator*=(mint c) {\n            for (int i = 0; i < (1 << d); i++)\
    \ {\n                for (int j = 0; j <= d; j++) data[i][j] *= c;\n         \
    \   }\n            return *this;\n        }\n        Zeta& operator/=(mint c)\
    \ {\n            return *this *= c.inv();\n        }\n        friend Zeta operator*(Zeta\
    \ l, mint c) {\n            return l *= c;\n        }\n        friend Zeta operator*(mint\
    \ c, Zeta r) {\n            return r *= c;\n        }\n        friend Zeta operator/(Zeta\
    \ l, mint c) {\n            return l /= c;\n        }\n        friend Zeta operator/(mint\
    \ c, Zeta r) {\n            return inv(std::move(r)) * c;\n        }\n    };\n\
    \n    // \u5143\u306E\u7A7A\u9593 -> \u30BC\u30FC\u30BF\u7A7A\u9593\n    static\
    \ Zeta to_zeta(const std::vector<mint>& a) {\n        assert(!a.empty() && std::has_single_bit(a.size()));\n\
    \        int d = std::countr_zero(a.size());\n        assert(d <= s);\n      \
    \  const auto& pc = get_pc();\n        Zeta res(d);\n        for (int i = 0; i\
    \ < (1 << d); i++) res.data[i][pc[i]] = a[i];\n        zeta(res.data, d);\n  \
    \      return res;\n    }\n\n    // \u30BC\u30FC\u30BF\u7A7A\u9593 -> \u5143\u306E\
    \u7A7A\u9593\uFF08\u53F3\u8FBA\u5024\u7248\uFF1A\u30D0\u30C3\u30D5\u30A1\u3092\
    \u518D\u5229\u7528\uFF09\n    static std::vector<mint> from_zeta(Zeta&& z) {\n\
    \        const auto& pc = get_pc();\n        mobius(z.data, z.d);\n        std::vector<mint>\
    \ res(1 << z.d);\n        for (int i = 0; i < (1 << z.d); i++) res[i] = z.data[i][pc[i]];\n\
    \        return res;\n    }\n\n    // \u30BC\u30FC\u30BF\u7A7A\u9593 -> \u5143\
    \u306E\u7A7A\u9593\uFF08\u5DE6\u8FBA\u5024\u7248\uFF1A\u5143\u306E Zeta \u3092\
    \u7834\u58CA\u3057\u306A\u3044\uFF09\n    static std::vector<mint> from_zeta(const\
    \ Zeta& z) {\n        Zeta tmp = z;\n        return from_zeta(std::move(tmp));\n\
    \    }\n\n    // \u30BC\u30FC\u30BF\u7A7A\u9593\u4E0A\u306E\u5404\u70B9\u591A\u9805\
    \u5F0F\u6F14\u7B97\u30D8\u30EB\u30D1\u30FC\n    template <typename Op>\n    static\
    \ Zeta apply_op(Zeta z, Op op) {\n        for (int i = 0; i < (1 << z.d); i++)\
    \ {\n            z.data[i] = op(z.data[i], z.d);\n        }\n        return z;\n\
    \    }\n\n    // --- \u30BC\u30FC\u30BF\u7A7A\u9593\u4E0A\u306E\u6F14\u7B97\u7FA4\
    \ ---\n\n    static Zeta inv(Zeta z) {\n        return apply_op(std::move(z),\
    \ [](const fps& f, int d) {\n            assert(f[0] != 0);\n            fps g{};\n\
    \            g[0] = f[0].inv();\n            for (int i = 1; i <= d; i++) {\n\
    \                mint sum = 0;\n                for (int j = 1; j <= i; j++) sum\
    \ += f[j] * g[i - j];\n                g[i] = -sum * g[0];\n            }\n  \
    \          return g;\n        });\n    }\n\n    static Zeta log(Zeta z) {\n  \
    \      const auto& inv_i = get_inv();\n        return apply_op(std::move(z), [&inv_i](const\
    \ fps& f, int d) {\n            assert(f[0] == 1);\n            fps g{};\n   \
    \         for (int i = 1; i <= d; i++) {\n                mint sum = 0;\n    \
    \            for (int j = 1; j < i; j++) sum += mint(i - j) * f[j] * g[i - j];\n\
    \                g[i] = f[i] - sum * inv_i[i];\n            }\n            return\
    \ g;\n        });\n    }\n\n    static Zeta exp(Zeta z) {\n        const auto&\
    \ inv_i = get_inv();\n        return apply_op(std::move(z), [&inv_i](const fps&\
    \ f, int d) {\n            assert(f[0] == 0);\n            fps g{};\n        \
    \    g[0] = 1;\n            for (int i = 1; i <= d; i++) {\n                mint\
    \ sum = 0;\n                for (int j = 1; j <= i; j++) sum += mint(j) * f[j]\
    \ * g[i - j];\n                g[i] = sum * inv_i[i];\n            }\n       \
    \     return g;\n        });\n    }\n\n    static Zeta pow(Zeta z, long long k)\
    \ {\n        assert(k >= 0);\n        if (k == 0) {\n            Zeta res(z.d);\n\
    \            for (int i = 0; i < (1 << z.d); i++) res.data[i][0] = 1;\n      \
    \      return res;\n        }\n        const auto& inv_i = get_inv();\n      \
    \  return apply_op(std::move(z), [&inv_i, k](const fps& f, int d) {\n        \
    \    fps g{};\n            int ord = 0;\n            while (ord <= d && f[ord]\
    \ == 0) ord++;\n            if (ord > d || ord > d / k) return g;\n\n        \
    \    mint c = f[ord];\n            mint inv_c = c.inv();\n            mint ck\
    \ = 1;\n            {\n                mint base = c;\n                long long\
    \ e = k;\n                while (e > 0) {\n                    if (e & 1) ck *=\
    \ base;\n                    base *= base;\n                    e >>= 1;\n   \
    \             }\n            }\n\n            int max_deg = d - ord * k;\n   \
    \         fps h{};\n            for (int i = 1; i <= max_deg; i++) h[i] = f[ord\
    \ + i] * inv_c;\n\n            fps p{};\n            p[0] = 1;\n            mint\
    \ mk = mint(k);\n            for (int i = 1; i <= max_deg; i++) {\n          \
    \      mint sum = 0;\n                for (int j = 1; j <= i; j++) {\n       \
    \             sum += (mk * j - (i - j)) * h[j] * p[i - j];\n                }\n\
    \                p[i] = sum * inv_i[i];\n            }\n\n            for (int\
    \ i = 0; i <= max_deg; i++) g[ord * k + i] = p[i] * ck;\n            return g;\n\
    \        });\n    }\n\n    static Zeta sqrt(Zeta z) {\n        const auto& inv_i\
    \ = get_inv();\n        mint inv2 = inv_i[2];\n        return apply_op(std::move(z),\
    \ [inv2](const fps& f, int d) {\n            assert(f[0] == 1);\n            fps\
    \ g{};\n            g[0] = 1;\n            for (int i = 1; i <= d; i++) {\n  \
    \              mint sum = 0;\n                for (int j = 1; j < i; j++) sum\
    \ += g[j] * g[i - j];\n                g[i] = (f[i] - sum) * inv2;\n         \
    \   }\n            return g;\n        });\n    }\n\n    static std::pair<Zeta,\
    \ Zeta> sin_cos(Zeta z) {\n        const auto& inv_i = get_inv();\n        int\
    \ d = z.d;\n        Zeta c(d);\n        for (int idx = 0; idx < (1 << d); idx++)\
    \ {\n            fps f = z.data[idx];\n            fps& s_poly = z.data[idx];\
    \  // z \u306E\u30D0\u30C3\u30D5\u30A1\u3092 sin \u7528\u306B\u518D\u5229\u7528\
    \n            fps& c_poly = c.data[idx];\n            assert(f[0] == 0);\n   \
    \         s_poly.fill(mint(0));\n            c_poly[0] = 1;\n            for (int\
    \ i = 1; i <= d; i++) {\n                mint sum_s = 0, sum_c = 0;\n        \
    \        for (int j = 1; j <= i; j++) {\n                    sum_s += mint(j)\
    \ * f[j] * c_poly[i - j];\n                    sum_c += mint(j) * f[j] * s_poly[i\
    \ - j];\n                }\n                s_poly[i] = sum_s * inv_i[i];\n  \
    \              c_poly[i] = -sum_c * inv_i[i];\n            }\n        }\n    \
    \    return {std::move(z), std::move(c)};\n    }\n\n    static Zeta zero(int d)\
    \ {\n        assert(0 <= d && d <= s);\n        return Zeta(d);\n    }\n\n   \
    \ static Zeta one(int d) {\n        assert(0 <= d && d <= s);\n        Zeta res(d);\n\
    \        for (int i = 0; i < (1 << d); i++) res.data[i][0] = 1;\n        return\
    \ res;\n    }\n    // --- \u5F93\u6765\u306E std::vector<mint> \u5165\u51FA\u529B\
    \u30E9\u30C3\u30D1\u30FC ---\n\n    static std::vector<mint> multiply(const std::vector<mint>&\
    \ a, const std::vector<mint>& b) {\n        assert(a.size() == b.size());\n  \
    \      return from_zeta(to_zeta(a) * to_zeta(b));\n    }\n    static std::vector<mint>\
    \ inv(const std::vector<mint>& a) {\n        return from_zeta(inv(to_zeta(a)));\n\
    \    }\n    static std::vector<mint> divide(const std::vector<mint>& a, const\
    \ std::vector<mint>& b) {\n        assert(a.size() == b.size());\n        return\
    \ from_zeta(to_zeta(a) / to_zeta(b));\n    }\n    static std::vector<mint> log(const\
    \ std::vector<mint>& a) {\n        return from_zeta(log(to_zeta(a)));\n    }\n\
    \    static std::vector<mint> exp(const std::vector<mint>& a) {\n        return\
    \ from_zeta(exp(to_zeta(a)));\n    }\n    static std::vector<mint> pow(const std::vector<mint>&\
    \ a, long long k) {\n        return from_zeta(pow(to_zeta(a), k));\n    }\n  \
    \  static std::vector<mint> sqrt(const std::vector<mint>& a) {\n        return\
    \ from_zeta(sqrt(to_zeta(a)));\n    }\n    static std::pair<std::vector<mint>,\
    \ std::vector<mint>> sin_cos(const std::vector<mint>& a) {\n        auto [sz,\
    \ cz] = sin_cos(to_zeta(a));\n        return {from_zeta(std::move(sz)), from_zeta(std::move(cz))};\n\
    \    }\n};"
  dependsOn: []
  isVerificationFile: false
  path: lib/set-function/set-power-series.hpp
  requiredBy:
  - lib/set-function/polynomial-composite-set-power-series.hpp
  - lib/set-function/exp-of-set-power-series.hpp
  timestamp: '2026-12-13 01:11:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: lib/set-function/set-power-series.hpp
layout: document
redirect_from:
- /library/lib/set-function/set-power-series.hpp
- /library/lib/set-function/set-power-series.hpp.html
title: lib/set-function/set-power-series.hpp
---
