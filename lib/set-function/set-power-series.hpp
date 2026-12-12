#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <utility>
#include <vector>

template <typename mint, int s>
struct SetPowerSeries {
    static_assert(0 <= s && s <= 30);
    using fps = std::array<mint, s + 1>;

   private:
    static const std::vector<int>& get_pc() {
        static const std::vector<int> pc = [] {
            std::vector<int> res(1 << s);
            for (int i = 1; i < (1 << s); i++) res[i] = res[i - (i & -i)] + 1;
            return res;
        }();
        return pc;
    }

    static const std::array<mint, s + 1>& get_inv() {
        static const std::array<mint, s + 1> inv_i = [] {
            std::array<mint, s + 1> res{};
            if constexpr (s >= 1) res[1] = 1;
            for (int i = 2; i <= s; i++) res[i] = mint(i).inv();
            return res;
        }();
        return inv_i;
    }

    static void zeta(std::vector<fps>& a, int d) {
        const auto& pc = get_pc();
        int n = 1 << d;
        for (int w = 1; w < n; w <<= 1) {
            for (int k = 0; k < n; k += w << 1) {
                for (int i = 0; i < w; ++i) {
                    int lim = pc[k + w + i];
                    for (int j = 0; j < lim; ++j) {
                        a[k + w + i][j] += a[k + i][j];
                    }
                }
            }
        }
    }

    static void mobius(std::vector<fps>& a, int d) {
        const auto& pc = get_pc();
        int n = 1 << d;
        for (int w = n >> 1; w; w >>= 1) {
            for (int k = 0; k < n; k += w << 1) {
                for (int i = 0; i < w; ++i) {
                    for (int j = pc[k + w + i]; j <= d; ++j) {
                        a[k + w + i][j] -= a[k + i][j];
                    }
                }
            }
        }
    }

   public:
    // ゼータ空間上の元を表すラッパー型
    struct Zeta {
        std::vector<fps> data;
        int d = 0;

        Zeta() : data(1), d(0) {
        }
        explicit Zeta(int _d) : data(1 << _d), d(_d) {
        }

        Zeta& operator+=(const Zeta& r) {
            assert(d == r.d);
            for (int i = 0; i < (1 << d); i++) {
                for (int j = 0; j <= d; j++) data[i][j] += r.data[i][j];
            }
            return *this;
        }

        Zeta& operator-=(const Zeta& r) {
            assert(d == r.d);
            for (int i = 0; i < (1 << d); i++) {
                for (int j = 0; j <= d; j++) data[i][j] -= r.data[i][j];
            }
            return *this;
        }

        Zeta& operator*=(const Zeta& r) {
            assert(d == r.d);
            for (int i = 0; i < (1 << d); i++) {
                fps c{};
                for (int j = 0; j <= d; j++) {
                    for (int k = 0; k <= d - j; k++) {
                        c[j + k] += data[i][j] * r.data[i][k];
                    }
                }
                data[i] = c;
            }
            return *this;
        }

        Zeta& operator/=(const Zeta& r) {
            assert(d == r.d);
            assert(r.data[0][0] != 0);
            mint inv_f0 = r.data[0][0].inv();
            for (int i = 0; i < (1 << d); i++) {
                const fps& f = r.data[i];
                fps g{};
                for (int j = 0; j <= d; j++) {
                    mint sum = 0;
                    for (int k = 1; k <= j; k++) sum += f[k] * g[j - k];
                    g[j] = (data[i][j] - sum) * inv_f0;
                }
                data[i] = g;
            }
            return *this;
        }

        friend Zeta operator+(Zeta l, const Zeta& r) {
            return l += r;
        }
        friend Zeta operator-(Zeta l, const Zeta& r) {
            return l -= r;
        }
        friend Zeta operator*(Zeta l, const Zeta& r) {
            return l *= r;
        }
        friend Zeta operator/(Zeta l, const Zeta& r) {
            return l /= r;
        }

        Zeta operator-() const {
            Zeta res = *this;
            for (int i = 0; i < (1 << d); i++) {
                for (int j = 0; j <= d; j++) res.data[i][j] = -res.data[i][j];
            }
            return res;
        }

        // 定数との加減算（1 - A などを直接書けるようにする）
        Zeta& operator+=(mint c) {
            for (int i = 0; i < (1 << d); i++) data[i][0] += c;
            return *this;
        }
        Zeta& operator-=(mint c) {
            for (int i = 0; i < (1 << d); i++) data[i][0] -= c;
            return *this;
        }
        friend Zeta operator+(Zeta l, mint c) {
            return l += c;
        }
        friend Zeta operator+(mint c, Zeta r) {
            return r += c;
        }
        friend Zeta operator-(Zeta l, mint c) {
            return l -= c;
        }
        friend Zeta operator-(mint c, Zeta r) {
            for (int i = 0; i < (1 << r.d); i++) {
                r.data[i][0] = c - r.data[i][0];
                for (int j = 1; j <= r.d; j++) r.data[i][j] = -r.data[i][j];
            }
            return r;
        }

        // スカラー倍・除算
        Zeta& operator*=(mint c) {
            for (int i = 0; i < (1 << d); i++) {
                for (int j = 0; j <= d; j++) data[i][j] *= c;
            }
            return *this;
        }
        Zeta& operator/=(mint c) {
            return *this *= c.inv();
        }
        friend Zeta operator*(Zeta l, mint c) {
            return l *= c;
        }
        friend Zeta operator*(mint c, Zeta r) {
            return r *= c;
        }
        friend Zeta operator/(Zeta l, mint c) {
            return l /= c;
        }
        friend Zeta operator/(mint c, Zeta r) {
            return inv(std::move(r)) * c;
        }
    };

    // 元の空間 -> ゼータ空間
    static Zeta to_zeta(const std::vector<mint>& a) {
        assert(!a.empty() && std::has_single_bit(a.size()));
        int d = std::countr_zero(a.size());
        assert(d <= s);
        const auto& pc = get_pc();
        Zeta res(d);
        for (int i = 0; i < (1 << d); i++) res.data[i][pc[i]] = a[i];
        zeta(res.data, d);
        return res;
    }

    // ゼータ空間 -> 元の空間（右辺値版：バッファを再利用）
    static std::vector<mint> from_zeta(Zeta&& z) {
        const auto& pc = get_pc();
        mobius(z.data, z.d);
        std::vector<mint> res(1 << z.d);
        for (int i = 0; i < (1 << z.d); i++) res[i] = z.data[i][pc[i]];
        return res;
    }

    // ゼータ空間 -> 元の空間（左辺値版：元の Zeta を破壊しない）
    static std::vector<mint> from_zeta(const Zeta& z) {
        Zeta tmp = z;
        return from_zeta(std::move(tmp));
    }

    // ゼータ空間上の各点多項式演算ヘルパー
    template <typename Op>
    static Zeta apply_op(Zeta z, Op op) {
        for (int i = 0; i < (1 << z.d); i++) {
            z.data[i] = op(z.data[i], z.d);
        }
        return z;
    }

    // --- ゼータ空間上の演算群 ---

    static Zeta inv(Zeta z) {
        return apply_op(std::move(z), [](const fps& f, int d) {
            assert(f[0] != 0);
            fps g{};
            g[0] = f[0].inv();
            for (int i = 1; i <= d; i++) {
                mint sum = 0;
                for (int j = 1; j <= i; j++) sum += f[j] * g[i - j];
                g[i] = -sum * g[0];
            }
            return g;
        });
    }

    static Zeta log(Zeta z) {
        const auto& inv_i = get_inv();
        return apply_op(std::move(z), [&inv_i](const fps& f, int d) {
            assert(f[0] == 1);
            fps g{};
            for (int i = 1; i <= d; i++) {
                mint sum = 0;
                for (int j = 1; j < i; j++) sum += mint(i - j) * f[j] * g[i - j];
                g[i] = f[i] - sum * inv_i[i];
            }
            return g;
        });
    }

    static Zeta exp(Zeta z) {
        const auto& inv_i = get_inv();
        return apply_op(std::move(z), [&inv_i](const fps& f, int d) {
            assert(f[0] == 0);
            fps g{};
            g[0] = 1;
            for (int i = 1; i <= d; i++) {
                mint sum = 0;
                for (int j = 1; j <= i; j++) sum += mint(j) * f[j] * g[i - j];
                g[i] = sum * inv_i[i];
            }
            return g;
        });
    }

    static Zeta pow(Zeta z, long long k) {
        assert(k >= 0);
        if (k == 0) {
            Zeta res(z.d);
            for (int i = 0; i < (1 << z.d); i++) res.data[i][0] = 1;
            return res;
        }
        const auto& inv_i = get_inv();
        return apply_op(std::move(z), [&inv_i, k](const fps& f, int d) {
            fps g{};
            int ord = 0;
            while (ord <= d && f[ord] == 0) ord++;
            if (ord > d || ord > d / k) return g;

            mint c = f[ord];
            mint inv_c = c.inv();
            mint ck = 1;
            {
                mint base = c;
                long long e = k;
                while (e > 0) {
                    if (e & 1) ck *= base;
                    base *= base;
                    e >>= 1;
                }
            }

            int max_deg = d - ord * k;
            fps h{};
            for (int i = 1; i <= max_deg; i++) h[i] = f[ord + i] * inv_c;

            fps p{};
            p[0] = 1;
            mint mk = mint(k);
            for (int i = 1; i <= max_deg; i++) {
                mint sum = 0;
                for (int j = 1; j <= i; j++) {
                    sum += (mk * j - (i - j)) * h[j] * p[i - j];
                }
                p[i] = sum * inv_i[i];
            }

            for (int i = 0; i <= max_deg; i++) g[ord * k + i] = p[i] * ck;
            return g;
        });
    }

    static Zeta sqrt(Zeta z) {
        const auto& inv_i = get_inv();
        mint inv2 = inv_i[2];
        return apply_op(std::move(z), [inv2](const fps& f, int d) {
            assert(f[0] == 1);
            fps g{};
            g[0] = 1;
            for (int i = 1; i <= d; i++) {
                mint sum = 0;
                for (int j = 1; j < i; j++) sum += g[j] * g[i - j];
                g[i] = (f[i] - sum) * inv2;
            }
            return g;
        });
    }

    static std::pair<Zeta, Zeta> sin_cos(Zeta z) {
        const auto& inv_i = get_inv();
        int d = z.d;
        Zeta c(d);
        for (int idx = 0; idx < (1 << d); idx++) {
            fps f = z.data[idx];
            fps& s_poly = z.data[idx];  // z のバッファを sin 用に再利用
            fps& c_poly = c.data[idx];
            assert(f[0] == 0);
            s_poly.fill(mint(0));
            c_poly[0] = 1;
            for (int i = 1; i <= d; i++) {
                mint sum_s = 0, sum_c = 0;
                for (int j = 1; j <= i; j++) {
                    sum_s += mint(j) * f[j] * c_poly[i - j];
                    sum_c += mint(j) * f[j] * s_poly[i - j];
                }
                s_poly[i] = sum_s * inv_i[i];
                c_poly[i] = -sum_c * inv_i[i];
            }
        }
        return {std::move(z), std::move(c)};
    }

    static Zeta zero(int d) {
        assert(0 <= d && d <= s);
        return Zeta(d);
    }

    static Zeta one(int d) {
        assert(0 <= d && d <= s);
        Zeta res(d);
        for (int i = 0; i < (1 << d); i++) res.data[i][0] = 1;
        return res;
    }
    // --- 従来の std::vector<mint> 入出力ラッパー ---

    static std::vector<mint> multiply(const std::vector<mint>& a, const std::vector<mint>& b) {
        assert(a.size() == b.size());
        return from_zeta(to_zeta(a) * to_zeta(b));
    }
    static std::vector<mint> inv(const std::vector<mint>& a) {
        return from_zeta(inv(to_zeta(a)));
    }
    static std::vector<mint> divide(const std::vector<mint>& a, const std::vector<mint>& b) {
        assert(a.size() == b.size());
        return from_zeta(to_zeta(a) / to_zeta(b));
    }
    static std::vector<mint> log(const std::vector<mint>& a) {
        return from_zeta(log(to_zeta(a)));
    }
    static std::vector<mint> exp(const std::vector<mint>& a) {
        return from_zeta(exp(to_zeta(a)));
    }
    static std::vector<mint> pow(const std::vector<mint>& a, long long k) {
        return from_zeta(pow(to_zeta(a), k));
    }
    static std::vector<mint> sqrt(const std::vector<mint>& a) {
        return from_zeta(sqrt(to_zeta(a)));
    }
    static std::pair<std::vector<mint>, std::vector<mint>> sin_cos(const std::vector<mint>& a) {
        auto [sz, cz] = sin_cos(to_zeta(a));
        return {from_zeta(std::move(sz)), from_zeta(std::move(cz))};
    }
};