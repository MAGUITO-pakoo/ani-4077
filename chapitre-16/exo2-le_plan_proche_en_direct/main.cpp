#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

static double profondeur(double f, double n, double d) {
    return (f + n) / (f - n) - 2.0 * f * n / ((f - n) * d);
}

static std::string decimales(double v, int nombre) {
    char tampon[64];
    std::snprintf(tampon, sizeof(tampon), "%.*f", nombre, v);
    return std::string(tampon);
}

int main() {
    double f = 0;
    int bits = 0;
    int k = 0;
    std::cin >> f >> bits;
    std::cin >> k;

    std::vector<double> plans(static_cast<size_t>(k));
    for (auto& n : plans) {
        std::cin >> n;
    }

    double d1 = 0, d2 = 0, grosseDalle = 0, ecart = 0;
    std::cin >> d1 >> d2;
    std::cin >> grosseDalle >> ecart;

    const double deuxB = std::ldexp(1.0, bits);

    long long premier = 0;
    long long dernier = 0;

    for (int i = 0; i < k; i++) {
        double n = plans[static_cast<size_t>(i)];

        long long niveaux =
            std::llround((profondeur(f, n, d2) - profondeur(f, n, d1)) / 2.0 * deuxB);

        long long va = std::llround((profondeur(f, n, grosseDalle) + 1.0) / 2.0 * (deuxB - 1.0));
        long long vb =
            std::llround((profondeur(f, n, grosseDalle + ecart) + 1.0) / 2.0 * (deuxB - 1.0));

        std::cout << "PROCHE " << decimales(n, 3) << " NIVEAUX " << niveaux << " DALLES " << va
                  << ' ' << vb << (va == vb ? " COMBAT" : " SEPAREES") << '\n';

        if (i == 0) {
            premier = niveaux;
        }
        dernier = niveaux;
    }

    if (k == 0) {
        std::cout << "GAIN AUCUN\n";
    } else if (premier == 0) {
        std::cout << "GAIN AUCUN\n";
    } else if (k == 1) {
        std::cout << "GAIN 1.00\n";
    } else {
        std::cout << "GAIN " << decimales(static_cast<double>(dernier) / static_cast<double>(premier), 2)
                  << '\n';
    }
    return 0;
}
