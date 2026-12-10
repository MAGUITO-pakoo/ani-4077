#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

static std::string decimales(double v, int nombre) {
    char tampon[64];
    std::snprintf(tampon, sizeof(tampon), "%.*f", nombre, v);
    return std::string(tampon);
}

int main() {
    double f = 0;
    int k = 0;
    std::cin >> f;
    std::cin >> k;

    std::vector<double> plans(static_cast<size_t>(k));
    for (auto& n : plans) {
        std::cin >> n;
    }

    int m = 0;
    std::cin >> m;
    std::vector<double> valeurs(static_cast<size_t>(m));
    for (auto& z : valeurs) {
        std::cin >> z;
    }

    for (double n : plans) {
        std::cout << "PROCHE " << decimales(n, 3) << '\n';

        for (double z : valeurs) {
            if (z < -1.0 || z > 1.0) {
                std::cout << "Z " << decimales(z, 3) << " HORS\n";
            } else {
                double d = 2.0 * f * n / ((f + n) - z * (f - n));
                std::cout << "Z " << decimales(z, 3) << " DISTANCE " << decimales(d, 3) << '\n';
            }
        }

        double moitie = 2.0 * f * n / (f + n);
        double pourcent = 100.0 * (moitie - n) / (f - n);
        std::cout << "MOITIE " << decimales(moitie, 3) << " POURCENT " << decimales(pourcent, 2)
                  << '\n';
    }
    return 0;
}
