---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: lib/fps/formal-power-series.hpp
    title: "\u591A\u9805\u5F0F/\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u30E9\u30A4\u30D6\
      \u30E9\u30EA"
  - icon: ':warning:'
    path: lib/fps/taylor-shift.hpp
    title: "\u5E73\u884C\u79FB\u52D5"
  - icon: ':warning:'
    path: lib/math/comb.hpp
    title: lib/math/comb.hpp
  - icon: ':warning:'
    path: lib/set-function/set-power-series.hpp
    title: lib/set-function/set-power-series.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    document_title: "\u96C6\u5408\u51AA\u7D1A\u6570\u306E\u5408\u6210"
    links: []
  bundledCode: "#line 2 \"lib/set-function/polynomial-composite-set-power-series.hpp\"\
    \n\n#include <cassert>\n#include <vector>\nusing namespace std;\n\n#line 2 \"\
    lib/fps/formal-power-series.hpp\"\n#include <algorithm>\n#line 4 \"lib/fps/formal-power-series.hpp\"\
    \n#include <cstdint>\n#include <utility>\n#line 7 \"lib/fps/formal-power-series.hpp\"\
    \n\ntemplate <typename mint>\nstruct FormalPowerSeries : std::vector<mint> {\n\
    \    using std::vector<mint>::std::vector;\n    using FPS = FormalPowerSeries;\n\
    \n    FPS& operator+=(const FPS& r) {\n        if (r.size() > this->size()) this->resize(r.size());\n\
    \        for (int i = 0; i < (int)r.size(); i++) (*this)[i] += r[i];\n       \
    \ return *this;\n    }\n\n    FPS& operator+=(const mint& r) {\n        if (this->empty())\
    \ this->resize(1);\n        (*this)[0] += r;\n        return *this;\n    }\n\n\
    \    FPS& operator-=(const FPS& r) {\n        if (r.size() > this->size()) this->resize(r.size());\n\
    \        for (int i = 0; i < (int)r.size(); i++) (*this)[i] -= r[i];\n       \
    \ return *this;\n    }\n\n    FPS& operator-=(const mint& r) {\n        if (this->empty())\
    \ this->resize(1);\n        (*this)[0] -= r;\n        return *this;\n    }\n\n\
    \    FPS& operator*=(const mint& v) {\n        for (int k = 0; k < (int)this->size();\
    \ k++) (*this)[k] *= v;\n        return *this;\n    }\n\n    FPS& operator/=(const\
    \ FPS& r) {\n        if (this->size() < r.size()) {\n            this->clear();\n\
    \            return *this;\n        }\n        int n = this->size() - r.size()\
    \ + 1;\n        if ((int)r.size() <= 64) {\n            FPS f(*this), g(r);\n\
    \            g.shrink();\n            mint coeff = g.back().inv();\n         \
    \   for (auto& x : g) x *= coeff;\n            int deg = (int)f.size() - (int)g.size()\
    \ + 1;\n            int gs = g.size();\n            FPS quo(deg);\n          \
    \  for (int i = deg - 1; i >= 0; i--) {\n                quo[i] = f[i + gs - 1];\n\
    \                for (int j = 0; j < gs; j++) f[i + j] -= quo[i] * g[j];\n   \
    \         }\n            *this = quo * coeff;\n            this->resize(n, mint(0));\n\
    \            return *this;\n        }\n        return *this = ((*this).rev().pre(n)\
    \ * r.rev().inv(n)).pre(n).rev();\n    }\n\n    FPS& operator%=(const FPS& r)\
    \ {\n        *this -= *this / r * r;\n        shrink();\n        return *this;\n\
    \    }\n\n    FPS operator+(const FPS& r) const {\n        return FPS(*this) +=\
    \ r;\n    }\n    FPS operator+(const mint& v) const {\n        return FPS(*this)\
    \ += v;\n    }\n    FPS operator-(const FPS& r) const {\n        return FPS(*this)\
    \ -= r;\n    }\n    FPS operator-(const mint& v) const {\n        return FPS(*this)\
    \ -= v;\n    }\n    FPS operator*(const FPS& r) const {\n        return FPS(*this)\
    \ *= r;\n    }\n    FPS operator*(const mint& v) const {\n        return FPS(*this)\
    \ *= v;\n    }\n    FPS operator/(const FPS& r) const {\n        return FPS(*this)\
    \ /= r;\n    }\n    FPS operator%(const FPS& r) const {\n        return FPS(*this)\
    \ %= r;\n    }\n    FPS operator-() const {\n        FPS ret(this->size());\n\
    \        for (int i = 0; i < (int)this->size(); i++) ret[i] = -(*this)[i];\n \
    \       return ret;\n    }\n\n    void shrink() {\n        while (this->size()\
    \ && this->back() == mint(0)) this->pop_back();\n    }\n\n    FPS rev() const\
    \ {\n        FPS ret(*this);\n        std::reverse(std::begin(ret), std::end(ret));\n\
    \        return ret;\n    }\n\n    FPS dot(FPS r) const {\n        FPS ret(std::min(this->size(),\
    \ r.size()));\n        for (int i = 0; i < (int)ret.size(); i++) ret[i] = (*this)[i]\
    \ * r[i];\n        return ret;\n    }\n\n    // \u524D sz \u9805\u3092\u53D6\u3063\
    \u3066\u304F\u308B\u3002sz \u306B\u8DB3\u308A\u306A\u3044\u9805\u306F 0 \u57CB\
    \u3081\u3059\u308B\n    FPS pre(int sz) const {\n        FPS ret(std::begin(*this),\n\
    \                std::begin(*this) + std::min((int)this->size(), sz));\n     \
    \   if ((int)ret.size() < sz) ret.resize(sz);\n        return ret;\n    }\n\n\
    \    FPS operator>>(int sz) const {\n        if ((int)this->size() <= sz) return\
    \ {};\n        FPS ret(*this);\n        ret.erase(ret.begin(), ret.begin() + sz);\n\
    \        return ret;\n    }\n\n    FPS operator<<(int sz) const {\n        FPS\
    \ ret(*this);\n        ret.insert(ret.begin(), sz, mint(0));\n        return ret;\n\
    \    }\n\n    FPS diff() const {\n        const int n = (int)this->size();\n \
    \       FPS ret(std::max(0, n - 1));\n        mint one(1), coeff(1);\n       \
    \ for (int i = 1; i < n; i++) {\n            ret[i - 1] = (*this)[i] * coeff;\n\
    \            coeff += one;\n        }\n        return ret;\n    }\n\n    FPS integral()\
    \ const {\n        const int n = (int)this->size();\n        FPS ret(n + 1);\n\
    \        ret[0] = mint(0);\n        if (n > 0) ret[1] = mint(1);\n        auto\
    \ mod = mint::mod();\n        for (int i = 2; i <= n; i++) ret[i] = (-ret[mod\
    \ % i]) * (mod / i);\n        for (int i = 0; i < n; i++) ret[i + 1] *= (*this)[i];\n\
    \        return ret;\n    }\n\n    mint eval(mint x) const {\n        mint r =\
    \ 0, w = 1;\n        for (auto& v : *this) r += w * v, w *= x;\n        return\
    \ r;\n    }\n\n    FPS log(int deg = -1) const {\n        assert(!(*this).empty()\
    \ && (*this)[0] == mint(1));\n        if (deg == -1) deg = (int)this->size();\n\
    \        return (this->diff() * this->inv(deg)).pre(deg - 1).integral();\n   \
    \ }\n\n    FPS pow(int64_t k, int deg = -1) const {\n        const int n = (int)this->size();\n\
    \        if (deg == -1) deg = n;\n        if (k == 0) {\n            FPS ret(deg);\n\
    \            if (deg) ret[0] = 1;\n            return ret;\n        }\n      \
    \  for (int i = 0; i < n; i++) {\n            if ((*this)[i] != mint(0)) {\n \
    \               mint rev = mint(1) / (*this)[i];\n                FPS ret = (((*this\
    \ * rev) >> i).log(deg) * k).exp(deg);\n                ret *= (*this)[i].pow(k);\n\
    \                ret = (ret << (i * k)).pre(deg);\n                if ((int)ret.size()\
    \ < deg) ret.resize(deg, mint(0));\n                return ret;\n            }\n\
    \            if (__int128_t(i + 1) * k >= deg) return FPS(deg, mint(0));\n   \
    \     }\n        return FPS(deg, mint(0));\n    }\n\n    static void* ntt_ptr;\n\
    \    static void set_fft();\n    FPS& operator*=(const FPS& r);\n    void ntt();\n\
    \    void intt();\n    void ntt_doubling();\n    static int ntt_pr();\n    FPS\
    \ inv(int deg = -1) const;\n    FPS exp(int deg = -1) const;\n};\ntemplate <typename\
    \ mint>\nvoid* FormalPowerSeries<mint>::ntt_ptr = nullptr;\n\n/**\n * @brief \u591A\
    \u9805\u5F0F/\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u30E9\u30A4\u30D6\u30E9\u30EA\
    \n */\n#line 4 \"lib/math/comb.hpp\"\n#include <type_traits>\r\n#line 6 \"lib/math/comb.hpp\"\
    \n\r\ntemplate <class T>\r\nstruct Comb {\r\n    std::vector<T> fac, invfac, invs;\r\
    \n\r\n    Comb(int MAX = 0) {\r\n        assert(T::mod() != 0 && \"Comb<mint>()\"\
    );\r\n        fac.resize(1, 1);\r\n        invfac.resize(1, 1);\r\n        invs.resize(1,\
    \ 1);\r\n        if (MAX > 0) extend(MAX + 1);\r\n    }\r\n\r\n    void extend(int\
    \ n) {\r\n        int sz = fac.size();\r\n        if (n < sz) return;\r\n    \
    \    long long p = T::mod();\r\n        int new_sz = std::min((long long)std::max(n\
    \ + 1, sz * 2), p);\r\n\r\n        fac.resize(new_sz);\r\n        invfac.resize(new_sz);\r\
    \n        invs.resize(new_sz);\r\n\r\n        for (int i = sz; i < new_sz; i++)\
    \ {\r\n            fac[i] = fac[i - 1] * i;\r\n        }\r\n        invfac[new_sz\
    \ - 1] = fac.back().inv();\r\n        invs[new_sz - 1] = invfac[new_sz - 1] *\
    \ fac[new_sz - 2];\r\n\r\n        for (int i = new_sz - 1; i > sz; i--) {\r\n\
    \            invfac[i - 1] = invfac[i] * i;\r\n            invs[i - 1] = invfac[i\
    \ - 1] * fac[i - 2];\r\n        }\r\n    }\r\n\r\n    T C(int n, int r) {\r\n\
    \        if (r < 0 || n < r) return 0;\r\n        extend(n);\r\n        return\
    \ fac[n] * invfac[r] * invfac[n - r];\r\n    }\r\n\r\n    inline T operator()(int\
    \ n, int r) {\r\n        return C(n, r);\r\n    }\r\n\r\n    T C_large(long long\
    \ n, int r) {\r\n        if (r < 0 || n < r) return 0;\r\n        extend(r);\r\
    \n        T res = 1;\r\n        for (int i = 0; i < r; i++) res = res * T(n -\
    \ i);\r\n        return res * invfac[r];\r\n    }\r\n\r\n    T Lucas(long long\
    \ n, long long r) {\r\n        if (n < 0 || r < 0 || n < r) return 0;\r\n    \
    \    if (r == 0) return 1;\r\n        long long p = T::mod();\r\n        T res\
    \ = 1;\r\n        while (n > 0 || r > 0) {\r\n            long long ni = n % p;\r\
    \n            long long ri = r % p;\r\n            if (ni < ri) return 0;\r\n\
    \            res = res * C(ni, ri);\r\n            n /= p;\r\n            r /=\
    \ p;\r\n        }\r\n        return res;\r\n    }\r\n\r\n    T P(int n, int r)\
    \ {\r\n        if (r < 0 || n < r) return 0;\r\n        extend(n);\r\n       \
    \ return fac[n] * invfac[n - r];\r\n    }\r\n\r\n    T P_large(int n, int r) {\r\
    \n        if (r < 0 || n < r) return 0;\r\n        T res = 1;\r\n        for (int\
    \ i = 0; i < r; i++) res = res * T(n - i);\r\n        return res;\r\n    }\r\n\
    \r\n    T fact(int n) {\r\n        if (n < 0) return 0;\r\n        extend(n);\r\
    \n        return fac[n];\r\n    }\r\n\r\n    T finv(int n) {\r\n        if (n\
    \ < 0) return 0;\r\n        extend(n);\r\n        return invfac[n];\r\n    }\r\
    \n\r\n    T inv(int n) {\r\n        if (n < 0) return -inv(-n);\r\n        extend(n);\r\
    \n        return invs[n];\r\n    }\r\n\r\n    T S2_single(int n, int k) {\r\n\
    \        if (k < 0 || n < k) return 0;\r\n        T res = 0;\r\n        for (int\
    \ i = 0; i <= k; i++) {\r\n            T x = i;\r\n            res = C(k, i) *\
    \ x.pow(n) - res;\r\n        }\r\n        return res * finv(k);\r\n    }\r\n\r\
    \n    T H(int n, int r) {\r\n        if (n < 0 || r < 0) return 0;\r\n       \
    \ return r == 0 ? 1 : C(n + r - 1, r);\r\n    }\r\n\r\n    template <typename\
    \ I>\r\n    T multinomial(const std::vector<I>& r) {\r\n        static_assert(std::is_integral<I>::value\
    \ == true);\r\n        int n = 0;\r\n        for (auto& x : r) {\r\n         \
    \   if (x < 0) return 0;\r\n            n += x;\r\n        }\r\n        T res\
    \ = fact(n);\r\n        for (auto& x : r) res *= finv(x);\r\n        return res;\r\
    \n    }\r\n\r\n    template <typename I>\r\n    T operator()(const std::vector<I>&\
    \ r) {\r\n        return multinomial(r);\r\n    }\r\n};\n#line 4 \"lib/fps/taylor-shift.hpp\"\
    \n\ntemplate <typename mint>\nFormalPowerSeries<mint> TaylorShift(FormalPowerSeries<mint>\
    \ f, mint a,\n                                    Comb<mint>& C) {\n    using\
    \ fps = FormalPowerSeries<mint>;\n    int N = f.size();\n    for (int i = 0; i\
    \ < N; i++) f[i] *= C.fact(i);\n    std::reverse(f.begin(), f.end());\n    fps\
    \ g(N, mint(1));\n    for (int i = 1; i < N; i++) g[i] = g[i - 1] * a * C.inv(i);\n\
    \    f = (f * g).pre(N);\n    std::reverse(f.begin(), f.end());\n    for (int\
    \ i = 0; i < N; i++) f[i] *= C.finv(i);\n    return f;\n}\n\n/**\n * @brief \u5E73\
    \u884C\u79FB\u52D5\n */\n#line 3 \"lib/set-function/set-power-series.hpp\"\n#include\
    \ <array>\n#include <bit>\n#line 8 \"lib/set-function/set-power-series.hpp\"\n\
    \ntemplate <typename mint, int s>\nstruct SetPowerSeries {\n    static_assert(0\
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
    \    }\n};\n#line 10 \"lib/set-function/polynomial-composite-set-power-series.hpp\"\
    \n\ntemplate <typename mint, int MAX = 21>\nvector<mint> polynomial_composite_set_power_series(int\
    \ n, FormalPowerSeries<mint> f,\n                                            \
    \       vector<mint> g) {\n    assert(0 <= n && n <= MAX);\n    static SubsetConvolution<mint,\
    \ MAX> ss;\n\n    Binomial<mint> binom(f.size());\n    if (g[0] != 0) {\n    \
    \    f = TaylorShift(f, g[0], binom);\n        g[0] = 0;\n    }\n    f.resize(n\
    \ + 1), g.resize(1 << n);\n\n    for (int i = 0; i <= n; i++) f[i] *= binom.fac(i);\n\
    \    vector h(n + 1, vector(n + 1, vector<mint>{}));\n    for (int i = 0; i <=\
    \ n; i++) h[0][i] = {f[i]};\n    for (int k = 1; k <= n; k++) {\n        auto\
    \ A = ss.lift({begin(g) + (1 << (k - 1)), begin(g) + (1 << k)});\n        ss.zeta(A);\n\
    \        for (int j = 0; j <= n - k; j++) {\n            h[k][j] = h[k - 1][j];\n\
    \            auto B = ss.lift(h[k - 1][j + 1]);\n            ss.zeta(B);\n   \
    \         ss.prod(B, A);\n            ss.mobius(B);\n            auto c = ss.unlift(B);\n\
    \            copy(begin(c), end(c), back_inserter(h[k][j]));\n        }\n    }\n\
    \    return h[n][0];\n}\n\n/**\n * @brief \u96C6\u5408\u51AA\u7D1A\u6570\u306E\
    \u5408\u6210\n */\n"
  code: "#pragma once\n\n#include <cassert>\n#include <vector>\nusing namespace std;\n\
    \n#include \"../fps/formal-power-series.hpp\"\n#include \"../fps/taylor-shift.hpp\"\
    \n#include \"set-power-series.hpp\"\n\ntemplate <typename mint, int MAX = 21>\n\
    vector<mint> polynomial_composite_set_power_series(int n, FormalPowerSeries<mint>\
    \ f,\n                                                   vector<mint> g) {\n \
    \   assert(0 <= n && n <= MAX);\n    static SubsetConvolution<mint, MAX> ss;\n\
    \n    Binomial<mint> binom(f.size());\n    if (g[0] != 0) {\n        f = TaylorShift(f,\
    \ g[0], binom);\n        g[0] = 0;\n    }\n    f.resize(n + 1), g.resize(1 <<\
    \ n);\n\n    for (int i = 0; i <= n; i++) f[i] *= binom.fac(i);\n    vector h(n\
    \ + 1, vector(n + 1, vector<mint>{}));\n    for (int i = 0; i <= n; i++) h[0][i]\
    \ = {f[i]};\n    for (int k = 1; k <= n; k++) {\n        auto A = ss.lift({begin(g)\
    \ + (1 << (k - 1)), begin(g) + (1 << k)});\n        ss.zeta(A);\n        for (int\
    \ j = 0; j <= n - k; j++) {\n            h[k][j] = h[k - 1][j];\n            auto\
    \ B = ss.lift(h[k - 1][j + 1]);\n            ss.zeta(B);\n            ss.prod(B,\
    \ A);\n            ss.mobius(B);\n            auto c = ss.unlift(B);\n       \
    \     copy(begin(c), end(c), back_inserter(h[k][j]));\n        }\n    }\n    return\
    \ h[n][0];\n}\n\n/**\n * @brief \u96C6\u5408\u51AA\u7D1A\u6570\u306E\u5408\u6210\
    \n */"
  dependsOn:
  - lib/fps/formal-power-series.hpp
  - lib/fps/taylor-shift.hpp
  - lib/math/comb.hpp
  - lib/set-function/set-power-series.hpp
  isVerificationFile: false
  path: lib/set-function/polynomial-composite-set-power-series.hpp
  requiredBy: []
  timestamp: '2026-12-13 01:11:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: lib/set-function/polynomial-composite-set-power-series.hpp
layout: document
redirect_from:
- /library/lib/set-function/polynomial-composite-set-power-series.hpp
- /library/lib/set-function/polynomial-composite-set-power-series.hpp.html
title: "\u96C6\u5408\u51AA\u7D1A\u6570\u306E\u5408\u6210"
---
