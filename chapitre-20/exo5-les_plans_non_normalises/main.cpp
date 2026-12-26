#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>

struct Plan {
    double a, b, c, d;
};

static double longueur(const Plan& p) {
    return std::sqrt(p.a * p.a + p.b * p.b + p.c * p.c);
}

// Nom du premier plan qui élimine la sphère, ou GARDE.
static std::string verdict(const Plan* plans, const char* const* noms, double x, double y, double z,
                           double r) {
    for (int i = 0; i < 6; i++) {
        double dist = plans[i].a * x + plans[i].b * y + plans[i].c * z + plans[i].d;
        if (dist < -r) {
            return noms[i];
        }
    }
    return "GARDE";
}

int main() {
    double fov, aspect, proche, lointain;
    int n = 0;
    std::cin >> fov >> aspect >> proche >> lointain >> n;

    const double pi = std::acos(-1.0);
    double f = 1.0 / std::tan(fov * pi / 180.0 / 2.0);
    double A = (lointain + proche) / (proche - lointain);
    double B = 2.0 * lointain * proche / (proche - lointain);

    // Lignes de la matrice de projection.
    double L0[4] = {f / aspect, 0, 0, 0};
    double L1[4] = {0, f, 0, 0};
    double L2[4] = {0, 0, A, B};
    double L3[4] = {0, 0, -1, 0};

    auto somme = [](const double* u, const double* v, double signe) {
        return Plan{u[0] + signe * v[0], u[1] + signe * v[1], u[2] + signe * v[2],
                    u[3] + signe * v[3]};
    };

    const char* const noms[6] = {"GAUCHE", "DROITE", "BAS", "HAUT", "PROCHE", "LOINTAIN"};
    Plan bruts[6] = {somme(L3, L0, 1), somme(L3, L0, -1), somme(L3, L1, 1),
                     somme(L3, L1, -1), somme(L3, L2, 1), somme(L3, L2, -1)};
    Plan normes[6];
    for (int i = 0; i < 6; i++) {
        double l = longueur(bruts[i]);
        normes[i] = {bruts[i].a / l, bruts[i].b / l, bruts[i].c / l, bruts[i].d / l};
        std::printf("%s %.4f\n", noms[i], l);
    }

    if (n == 0) {
        std::printf("AUCUNE SPHERE\n");
        return 0;
    }

    int aTort = 0, enTrop = 0;
    for (int k = 1; k <= n; k++) {
        double x, y, z, r;
        std::cin >> x >> y >> z >> r;
        std::string v1 = verdict(normes, noms, x, y, z, r);
        std::string v2 = verdict(bruts, noms, x, y, z, r);
        if (v1 == "GARDE" && v2 != "GARDE") aTort++;
        if (v1 != "GARDE" && v2 == "GARDE") enTrop++;
        std::printf("%d %s %s\n", k, v1.c_str(), v2.c_str());
    }
    std::printf("A-TORT %d EN-TROP %d\n", aTort, enTrop);
    return 0;
}
