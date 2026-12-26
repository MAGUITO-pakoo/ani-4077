#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <vector>

struct Plan {
    double a, b, c, d;
};

int main() {
    double k = 0;
    int p = 0;
    std::cin >> k >> p;
    std::vector<Plan> plans(static_cast<size_t>(p));
    for (auto& pl : plans) {
        std::cin >> pl.a >> pl.b >> pl.c >> pl.d;
        // Les plans sont normalisés avant tout test.
        double l = std::sqrt(pl.a * pl.a + pl.b * pl.b + pl.c * pl.c);
        pl.a /= l; pl.b /= l; pl.c /= l; pl.d /= l;
    }

    int n = 0;
    std::cin >> n;
    if (n == 0) {
        std::printf("AUCUN\n");
        return 0;
    }

    auto dehors = [&](double x, double y, double z, double q) {
        for (const Plan& pl : plans) {
            if (pl.a * x + pl.b * y + pl.c * z + pl.d < -q) {
                return true;
            }
        }
        return false;
    };

    int gardes = 0, elimines = 0, disparaissent = 0;
    for (int i = 1; i <= n; i++) {
        double x, y, z, sx, sy, sz, rayon, demi;
        std::cin >> x >> y >> z >> sx >> sy >> sz >> rayon >> demi;
        // Une échelle négative retourne l'objet, mais la taille est la valeur absolue.
        double plusGrande = std::max({std::fabs(sx), std::fabs(sy), std::fabs(sz)});
        double R = rayon / k * plusGrande;
        double t = demi * std::sqrt(sx * sx + sy * sy + sz * sz);

        const char* verdict;
        if (!dehors(x, y, z, R)) {
            verdict = "GARDE";
            gardes++;
        } else if (!dehors(x, y, z, t)) {
            verdict = "DISPARAIT";
            disparaissent++;
        } else {
            verdict = "ELIMINE";
            elimines++;
        }
        std::printf("%d %.3f %.3f %s\n", i, R, t, verdict);
    }
    std::printf("GARDES %d ELIMINES %d DISPARAISSENT %d\n", gardes, elimines, disparaissent);
    return 0;
}
