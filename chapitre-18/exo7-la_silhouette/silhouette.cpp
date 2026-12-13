#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>

// Une valeur de moins d'une demi-unité de sa dernière décimale s'affiche sans signe moins.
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
    double R = 0, h = 0, a = 0, f = 0, lx = 0, lz = 0, x0 = 0, pas = 0;
    int n = 0;
    std::cin >> R >> h >> a >> f >> lx >> lz >> x0 >> pas >> n;

    double norme = std::sqrt(lx * lx + lz * lz);
    lx /= norme;
    lz /= norme;

    const double eps = 1e-9;
    int c1 = 0, c2 = 0, c3 = 0;
    double ecartMax = 0.0;

    for (int i = 0; i < n; i++) {
        double x = x0 + i * pas;
        double ax = std::fabs(x);

        // Le contact ne regarde que la géométrie : la carte de normales n'y entre jamais.
        if (ax <= R + eps) {
            c1++;
            c2++;
            c3++;

            double u = x / R;
            double reste = 1.0 - u * u;
            double nx = u;
            double nz = std::sqrt(reste > 0.0 ? reste : 0.0);

            // La normale n'est perturbée qu'après le contact.
            double tx = nz, tz = -nx;
            double b = a * std::sin(f * x);
            double px = tx * b + nx, pz = tz * b + nz;
            double l = std::sqrt(px * px + pz * pz);
            px /= l;
            pz /= l;

            double sans = nx * lx + nz * lz;
            double relief = px * lx + pz * lz;
            if (sans < 0.0) sans = 0.0;
            if (relief < 0.0) relief = 0.0;

            double ecart = std::fabs(sans - relief);
            if (ecart > ecartMax) {
                ecartMax = ecart;
            }

            std::cout << formater(x, 2) << " SANS " << formater(sans, 3) << " RELIEF "
                      << formater(relief, 3) << '\n';
        } else if (ax <= R + h + eps) {
            c3++;
            std::cout << formater(x, 2) << " BORD\n";
        } else {
            std::cout << formater(x, 2) << " VIDE\n";
        }
    }

    std::cout << "CONTOUR " << c1 << ' ' << c2 << ' ' << c3 << '\n';
    std::cout << "ECART " << formater(ecartMax, 3) << '\n';
    return 0;
}
