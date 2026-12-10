#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Vec {
    double x, y, z;
};

// Trois décimales, jamais de zéro négatif.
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

static std::string ecrire(const Vec& v) {
    return formater(v.x, 3) + ' ' + formater(v.y, 3) + ' ' + formater(v.z, 3);
}

// Rotation autour de l'axe Y, l'angle est en radians.
static Vec tourner(const Vec& p, double a) {
    double c = std::cos(a);
    double s = std::sin(a);
    return {p.x * c + p.z * s, p.y, -p.x * s + p.z * c};
}

int main() {
    Vec position{}, local{};
    double echelle = 1.0;
    int nombre = 0;
    std::cin >> position.x >> position.y >> position.z;
    std::cin >> echelle;
    std::cin >> local.x >> local.y >> local.z;
    std::cin >> nombre;

    std::vector<double> angles(static_cast<size_t>(nombre));
    for (auto& a : angles) {
        std::cin >> a;
    }

    const double pi = std::acos(-1.0);

    // On commence toujours par l'échelle.
    Vec mis{local.x * echelle, local.y * echelle, local.z * echelle};

    for (double degres : angles) {
        double a = degres * pi / 180.0;

        // Ordre BON : échelle, rotation, puis translation. L'objet tourne sur lui-même.
        Vec tourne = tourner(mis, a);
        Vec bon{tourne.x + position.x, tourne.y + position.y, tourne.z + position.z};

        // Ordre INVERSE : échelle, translation, puis rotation. On fait tourner le déplacement aussi.
        Vec deplace{mis.x + position.x, mis.y + position.y, mis.z + position.z};
        Vec inverse = tourner(deplace, a);

        std::cout << "ANGLE " << formater(degres, 0) << " BON " << ecrire(bon) << " INVERSE "
                  << ecrire(inverse) << '\n';
    }

    double rayon = std::sqrt(position.x * position.x + position.z * position.z);
    std::cout << "ORBITE " << formater(rayon, 3) << '\n';
    return 0;
}
