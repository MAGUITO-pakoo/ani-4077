#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Pastille {
    double x, y, l, h;
};

// Une valeur plus petite qu'une demi-unité de la dernière décimale s'affiche zéro, sans signe.
static std::string formater(double v, int decimales) {
    char tampon[64];
    std::snprintf(tampon, sizeof(tampon), "%.*f", decimales, v);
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
    long long w0 = 1, h0 = 1;
    int nombre = 0;
    std::cin >> w0 >> h0;
    std::cin >> nombre;

    std::vector<Pastille> pastilles(static_cast<size_t>(nombre));
    for (auto& p : pastilles) {
        std::cin >> p.x >> p.y >> p.l >> p.h;
    }

    int tailles = 0;
    std::cin >> tailles;

    const double marge = 1e-9;
    int sorties = 0;

    for (int i = 0; i < tailles; i++) {
        long long w = 1, h = 1;
        std::cin >> w >> h;

        double sx = 2.0 / static_cast<double>(w);
        double sy = 2.0 / static_cast<double>(h);

        const char* identite = "DEFORMEE";
        if (w == w0 && h == h0) {
            identite = "FIXE";
        } else if (w * h0 == h * w0) {
            identite = "DEPLACEE";
        }

        std::cout << "FENETRE " << w << ' ' << h << " ORTHO " << formater(sx, 9) << ' '
                  << formater(sy, 9) << " IDENTITE " << identite << '\n';

        double echelleX = static_cast<double>(w) / static_cast<double>(w0);
        double echelleY = static_cast<double>(h) / static_cast<double>(h0);

        for (int k = 0; k < nombre; k++) {
            const Pastille& p = pastilles[static_cast<size_t>(k)];

            // L'interface figée en coordonnées normalisées suit la fenêtre.
            std::cout << (k + 1) << " PIXELS " << formater(p.x * echelleX, 1) << ' '
                      << formater(p.y * echelleY, 1) << ' ' << formater(p.l * echelleX, 1) << ' '
                      << formater(p.h * echelleY, 1) << '\n';

            // L'interface posée en pixels passe par la projection de la nouvelle fenêtre.
            double x0 = 2.0 * p.x / static_cast<double>(w) - 1.0;
            double y0 = 2.0 * p.y / static_cast<double>(h) - 1.0;
            double x1 = 2.0 * (p.x + p.l) / static_cast<double>(w) - 1.0;
            double y1 = 2.0 * (p.y + p.h) / static_cast<double>(h) - 1.0;

            bool dedans = x0 >= -1.0 - marge && y0 >= -1.0 - marge && x1 <= 1.0 + marge &&
                          y1 <= 1.0 + marge;
            if (!dedans) {
                sorties++;
            }

            std::cout << (k + 1) << " NDC " << formater(x0, 3) << ' ' << formater(y0, 3) << ' '
                      << formater(x1, 3) << ' ' << formater(y1, 3) << (dedans ? " DEDANS" : " SORT")
                      << '\n';
        }
    }

    std::cout << "SORTIES " << sorties << '\n';
    return 0;
}
