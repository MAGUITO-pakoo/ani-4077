#include <cmath>
#include <iostream>
#include <string>
#include <vector>

struct V2 {
    double x, z;
};

static double point(const V2& a, const V2& b) {
    return a.x * b.x + a.z * b.z;
}

int main() {
    double cx, cz, dx, dz, demi, proche, lointain, x0, z0, pas, r;
    long long lignes = 0, colonnes = 0;
    std::cin >> cx >> cz >> dx >> dz >> demi >> proche >> lointain;
    std::cin >> x0 >> z0 >> pas >> lignes >> colonnes >> r;

    if (lignes <= 0 || colonnes <= 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    // La direction n'est pas forcément de longueur 1 : on la normalise d'abord.
    double longueur = std::sqrt(dx * dx + dz * dz);
    V2 d{dx / longueur, dz / longueur};
    V2 g{-d.z, d.x};

    const double pi = std::acos(-1.0);
    double a = demi * pi / 180.0;
    double s = std::sin(a), co = std::cos(a);

    V2 n1{s * d.x - co * g.x, s * d.z - co * g.z};
    V2 n2{s * d.x + co * g.x, s * d.z + co * g.z};

    long long gardes = 0, elimines = 0;
    for (long long i = 0; i < lignes; i++) {
        std::string ligne;
        for (long long j = 0; j < colonnes; j++) {
            V2 v{x0 + j * pas - cx, z0 + i * pas - cz};
            double dist[4] = {point(n1, v), point(n2, v), point(d, v) - proche,
                              lointain - point(d, v)};
            // La sphère est dehors si elle est entièrement du mauvais côté d'un plan.
            bool dehors = false;
            for (double q : dist) {
                if (q < -r) {
                    dehors = true;
                }
            }
            if (dehors) {
                elimines++;
                ligne += '.';
            } else {
                gardes++;
                ligne += '#';
            }
        }
        std::cout << ligne << '\n';
    }

    std::cout << "GARDES " << gardes << " ELIMINES " << elimines << " POURCENT "
              << elimines * 100 / (lignes * colonnes) << '\n';
    return 0;
}
