#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Vec {
    double x, y, z;
};

static double produitScalaire(const Vec& a, const Vec& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static Vec produitVectoriel(const Vec& a, const Vec& b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

static Vec normaliser(const Vec& a) {
    double l = std::sqrt(produitScalaire(a, a));
    return {a.x / l, a.y / l, a.z / l};
}

// Un nombre avec une valeur plus petite qu'une demi-unité de sa dernière décimale : zéro, sans signe.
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
    Vec normale{}, tangente{}, lumiere{};
    int octets[3];
    double seuil = 0;
    int k = 0;
    std::cin >> normale.x >> normale.y >> normale.z;
    std::cin >> tangente.x >> tangente.y >> tangente.z;
    std::cin >> octets[0] >> octets[1] >> octets[2];
    std::cin >> lumiere.x >> lumiere.y >> lumiere.z;
    std::cin >> seuil;
    std::cin >> k;

    std::vector<double> forces(static_cast<size_t>(k));
    for (auto& f : forces) {
        std::cin >> f;
    }

    const double pi = std::acos(-1.0);

    Vec N = normaliser(normale);
    Vec L = normaliser(lumiere);

    // La tangente est redressée avant de calculer B.
    double projection = produitScalaire(N, tangente);
    Vec T = normaliser({tangente.x - N.x * projection, tangente.y - N.y * projection,
                        tangente.z - N.z * projection});
    Vec B = produitVectoriel(N, T);

    // La carte se lit en donnée.
    double m[3];
    for (int i = 0; i < 3; i++) {
        m[i] = 2.0 * octets[i] / 255.0 - 1.0;
    }

    for (double f : forces) {
        // La force s'applique à m.x et m.y, jamais à m.z.
        double mx = f * m[0];
        double my = f * m[1];
        Vec n = normaliser({T.x * mx + B.x * my + N.x * m[2], T.y * mx + B.y * my + N.y * m[2],
                            T.z * mx + B.z * my + N.z * m[2]});

        double c = produitScalaire(n, N);
        if (c > 1.0) {
            c = 1.0;
        }
        if (c < -1.0) {
            c = -1.0;
        }
        double angle = std::acos(c) * 180.0 / pi;

        double diffus = produitScalaire(n, L);
        if (diffus < 0.0) {
            diffus = 0.0;
        }

        std::cout << "FORCE " << formater(f, 2) << " ANGLE " << formater(angle, 2) << " DIFFUS "
                  << formater(diffus, 3) << (angle > seuil ? " EXCESSIF" : " CREDIBLE") << '\n';
    }

    double limite = std::tan(seuil * pi / 180.0) * m[2] / std::sqrt(m[0] * m[0] + m[1] * m[1]);
    std::cout << "LIMITE " << formater(limite, 3) << '\n';
    return 0;
}
