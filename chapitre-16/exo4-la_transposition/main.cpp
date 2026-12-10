#include <cstdio>
#include <iostream>
#include <string>

static std::string formater(double v) {
    char tampon[64];
    std::snprintf(tampon, sizeof(tampon), "%.3f", v);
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

// Rend ce qui s'écrit après le mot COLONNES ou LIGNES.
static std::string projeter(const double m[16], const double p[4], bool colonnes) {
    double c[4];
    for (int r = 0; r < 4; r++) {
        if (colonnes) {
            c[r] = m[r] * p[0] + m[4 + r] * p[1] + m[8 + r] * p[2] + m[12 + r] * p[3];
        } else {
            c[r] = m[4 * r] * p[0] + m[4 * r + 1] * p[1] + m[4 * r + 2] * p[2] +
                   m[4 * r + 3] * p[3];
        }
    }
    double w = c[3];
    if (w <= 0.0) {
        return "DERRIERE";
    }
    double X = c[0] / w;
    double Y = c[1] / w;
    double Z = c[2] / w;
    bool visible = X >= -1.0 && X <= 1.0 && Y >= -1.0 && Y <= 1.0 && Z >= -1.0 && Z <= 1.0;
    return formater(X) + ' ' + formater(Y) + ' ' + formater(Z) + (visible ? " VISIBLE" : " HORS");
}

int main() {
    double m[16];
    for (double& coefficient : m) {
        std::cin >> coefficient;
    }

    int nombre = 0;
    std::cin >> nombre;

    int changes = 0;
    for (int k = 1; k <= nombre; k++) {
        double p[4] = {0.0, 0.0, 0.0, 1.0};
        std::cin >> p[0] >> p[1] >> p[2];

        std::string colonnes = projeter(m, p, true);
        std::string lignes = projeter(m, p, false);

        std::cout << k << " COLONNES " << colonnes << '\n';
        std::cout << k << " LIGNES " << lignes << '\n';
        if (colonnes != lignes) {
            changes++;
        }
    }

    bool symetrique = true;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (m[4 * i + j] != m[4 * j + i]) {
                symetrique = false;
            }
        }
    }

    std::cout << "CHANGES " << changes << '\n';
    std::cout << (symetrique ? "SYMETRIQUE OUI" : "SYMETRIQUE NON") << '\n';
    return 0;
}
