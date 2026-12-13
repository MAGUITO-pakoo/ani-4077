#include <cmath>
#include <iostream>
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

// Un octet lu en donnée vaut c ; lu en couleur, la carte défait la courbe sRGB.
static double lire(int octet, bool couleur) {
    double c = octet / 255.0;
    if (!couleur) {
        return c;
    }
    if (c <= 0.04045) {
        return c / 12.92;
    }
    return std::pow((c + 0.055) / 1.055, 2.4);
}

static int versOctet(double c) {
    if (c < 0.0) {
        c = 0.0;
    }
    if (c > 1.0) {
        c = 1.0;
    }
    return static_cast<int>(std::floor(255.0 * c + 0.5));
}

struct Octets {
    int r, g, b;
    bool operator!=(const Octets& autre) const {
        return r != autre.r || g != autre.g || b != autre.b;
    }
};

int main() {
    Vec lumiere{}, normale{}, tangente{}, teinte{};
    double force = 0;
    std::cin >> lumiere.x >> lumiere.y >> lumiere.z;
    std::cin >> normale.x >> normale.y >> normale.z;
    std::cin >> tangente.x >> tangente.y >> tangente.z;
    std::cin >> force;
    std::cin >> teinte.x >> teinte.y >> teinte.z;

    int pixels = 0;
    std::cin >> pixels;

    Vec L = normaliser(lumiere);
    Vec N = normaliser(normale);

    // Le repère tangent : la tangente redressée perpendiculaire à N, puis B = N x T.
    double projection = produitScalaire(N, tangente);
    Vec T = normaliser({tangente.x - N.x * projection, tangente.y - N.y * projection,
                        tangente.z - N.z * projection});
    Vec B = produitVectoriel(N, T);

    int differences[3] = {0, 0, 0};

    for (int k = 1; k <= pixels; k++) {
        int a[3], h[3];
        std::cin >> a[0] >> a[1] >> a[2] >> h[0] >> h[1] >> h[2];

        // L'albédo se lit toujours en couleur.
        double albedo[3] = {lire(a[0], true), lire(a[1], true), lire(a[2], true)};

        auto perturbee = [&](bool carteEnCouleur) {
            double m[3];
            for (int i = 0; i < 3; i++) {
                m[i] = 2.0 * lire(h[i], carteEnCouleur) - 1.0;
            }
            double mx = m[0] * force;
            double my = m[1] * force;
            return normaliser({T.x * mx + B.x * my + N.x * m[2], T.y * mx + B.y * my + N.y * m[2],
                               T.z * mx + B.z * my + N.z * m[2]});
        };

        auto eclairer = [&](const Vec& n) {
            double d = produitScalaire(n, L);
            if (d < 0.0) {
                d = 0.0;
            }
            double facteur = 0.28 + 0.72 * d;
            return Octets{versOctet(albedo[0] * teinte.x * facteur),
                          versOctet(albedo[1] * teinte.y * facteur),
                          versOctet(albedo[2] * teinte.z * facteur)};
        };

        Vec nDonnee = perturbee(false);
        Vec nCouleur = perturbee(true);

        Octets complet = eclairer(nDonnee);
        Octets sansRelief = eclairer(N);
        Octets relief{versOctet(nDonnee.x * 0.5 + 0.5), versOctet(nDonnee.y * 0.5 + 0.5),
                      versOctet(nDonnee.z * 0.5 + 0.5)};
        Octets srgbFaux = eclairer(nCouleur);

        auto ecrire = [&](const char* nom, const Octets& o) {
            std::cout << k << ' ' << nom << ' ' << o.r << ' ' << o.g << ' ' << o.b << '\n';
        };
        ecrire("COMPLET", complet);
        ecrire("SANS-RELIEF", sansRelief);
        ecrire("RELIEF", relief);
        ecrire("SRGB-FAUX", srgbFaux);

        if (sansRelief != complet) {
            differences[0]++;
        }
        if (relief != complet) {
            differences[1]++;
        }
        if (srgbFaux != complet) {
            differences[2]++;
        }
    }

    std::cout << "DIFFERENCES SANS-RELIEF " << differences[0] << " RELIEF " << differences[1]
              << " SRGB-FAUX " << differences[2] << '\n';
    return 0;
}
