#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>

// Six décimales, jamais de zéro négatif.
static std::string formater(double v) {
    char tampon[64];
    std::snprintf(tampon, sizeof(tampon), "%.6f", v);
    std::string s(tampon);
    if (s[0] == '-') {
        bool nul = true;
        for (char c : s) {
            if (c >= '1' && c <= '9') {
                nul = false;
            }
        }
        if (nul) {
            s.erase(0, 1);
        }
    }
    return s;
}

int main() {
    int nombre = 0;
    std::cin >> nombre;

    const double pi = std::acos(-1.0);

    for (int k = 1; k <= nombre; k++) {
        double champ = 0, aspect = 0, n = 0, f = 0;
        std::cin >> champ >> aspect >> n >> f;

        // Les raisons sont testées dans l'ordre, seule la première s'affiche.
        const char* raison = nullptr;
        if (!(champ > 0.0 && champ < 180.0)) {
            raison = "CHAMP";
        } else if (aspect <= 0.0) {
            raison = "ASPECT";
        } else if (n <= 0.0) {
            raison = "PROCHE";
        } else if (!(f > n)) {
            raison = "LOINTAIN";
        }

        if (raison != nullptr) {
            std::cout << "MATRICE " << k << " INVALIDE " << raison << '\n';
            continue;
        }

        double t = std::tan(champ * pi / 180.0 / 2.0);

        double m[16] = {0.0};
        m[0] = 1.0 / (aspect * t);
        m[5] = 1.0 / t;
        m[10] = (f + n) / (n - f);
        m[11] = -1.0;
        m[14] = 2.0 * f * n / (n - f);

        std::cout << "MATRICE " << k << '\n';
        for (int c = 0; c < 4; c++) {
            std::cout << "COLONNE " << c << ' ' << formater(m[4 * c]) << ' ' << formater(m[4 * c + 1])
                      << ' ' << formater(m[4 * c + 2]) << ' ' << formater(m[4 * c + 3]) << '\n';
        }

        // On vérifie les plans par un produit : le point (0, 0, -d, 1) puis la division par w.
        double zProche = (m[10] * -n + m[14]) / (m[11] * -n);
        double zLointain = (m[10] * -f + m[14]) / (m[11] * -f);
        std::cout << "PROCHE " << formater(zProche) << '\n';
        std::cout << "LOINTAIN " << formater(zLointain) << '\n';
    }
    return 0;
}
