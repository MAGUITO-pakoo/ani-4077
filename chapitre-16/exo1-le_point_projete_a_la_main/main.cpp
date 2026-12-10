#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>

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
    double longueur = std::sqrt(produitScalaire(a, a));
    return {a.x / longueur, a.y / longueur, a.z / longueur};
}

// Trois décimales, jamais de zéro négatif.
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

int main() {
    Vec oeil{}, cible{};
    double champ = 0, aspect = 1, n = 1, f = 2;
    int nombre = 0;
    std::cin >> oeil.x >> oeil.y >> oeil.z;
    std::cin >> cible.x >> cible.y >> cible.z;
    std::cin >> champ >> aspect >> n >> f;
    std::cin >> nombre;

    // La vue : avant, puis droite, puis haut, dans cet ordre.
    Vec avant = normaliser({cible.x - oeil.x, cible.y - oeil.y, cible.z - oeil.z});
    Vec droite = normaliser(produitVectoriel(avant, {0.0, 1.0, 0.0}));
    Vec haut = produitVectoriel(droite, avant);

    // Le champ est donné en degrés : radians d'abord, tangente de la moitié ensuite.
    const double pi = std::acos(-1.0);
    double t = std::tan(champ * pi / 180.0 / 2.0);
    double A = (f + n) / (n - f);
    double B = 2.0 * f * n / (n - f);

    for (int k = 1; k <= nombre; k++) {
        Vec p{};
        std::cin >> p.x >> p.y >> p.z;
        Vec d{p.x - oeil.x, p.y - oeil.y, p.z - oeil.z};

        double vx = produitScalaire(droite, d);
        double vy = produitScalaire(haut, d);
        double vz = -produitScalaire(avant, d);

        double cx = vx / (aspect * t);
        double cy = vy / t;
        double cz = A * vz + B;
        double w = -vz;

        // On teste w avant de diviser.
        if (w <= 0.0) {
            std::cout << k << ' ' << formater(w) << " DERRIERE\n";
            continue;
        }

        double X = cx / w;
        double Y = cy / w;
        double Z = cz / w;
        bool visible = X >= -1.0 && X <= 1.0 && Y >= -1.0 && Y <= 1.0 && Z >= -1.0 && Z <= 1.0;

        std::cout << k << ' ' << formater(w) << ' ' << formater(X) << ' ' << formater(Y) << ' '
                  << formater(Z) << (visible ? " VISIBLE" : " HORS") << '\n';
    }
    return 0;
}
