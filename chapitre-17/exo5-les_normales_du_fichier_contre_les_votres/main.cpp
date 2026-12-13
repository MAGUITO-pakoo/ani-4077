#include <cmath>
#include <iostream>
#include <vector>

struct Vec {
    double x, y, z;
};

static double longueur(const Vec& v) {
    return std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

static double scalaire(const Vec& a, const Vec& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static Vec produitVectoriel(const Vec& u, const Vec& v) {
    return {u.y * v.z - u.z * v.y, u.z * v.x - u.x * v.z, u.x * v.y - u.y * v.x};
}

// Divise par la longueur ; sous le seuil, la normale vaut (0, 1, 0).
static Vec normaliser(const Vec& v) {
    double l = longueur(v);
    if (l <= 0.00000001) {
        return {0.0, 1.0, 0.0};
    }
    return {v.x / l, v.y / l, v.z / l};
}

static long long millieme(double c) {
    return static_cast<long long>(std::floor(c * 1000.0 + 0.5));
}

// Angle entre deux vecteurs unitaires, en degrés.
static double angle(const Vec& a, const Vec& b) {
    double c = scalaire(a, b);
    if (c > 1.0) {
        c = 1.0;
    }
    if (c < -1.0) {
        c = -1.0;
    }
    return std::acos(c) * 180.0 / std::acos(-1.0);
}

int main() {
    int sommets = 0;
    std::cin >> sommets;

    if (sommets == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    std::vector<Vec> positions(static_cast<size_t>(sommets));
    for (auto& p : positions) {
        std::cin >> p.x >> p.y >> p.z;
    }

    int nombreTriangles = 0;
    std::cin >> nombreTriangles;
    struct Triangle {
        int a, b, c;
    };
    std::vector<Triangle> triangles(static_cast<size_t>(nombreTriangles));
    for (auto& t : triangles) {
        std::cin >> t.a >> t.b >> t.c;
    }

    int nombreFichier = 0;
    std::cin >> nombreFichier;
    std::vector<Vec> fichier(static_cast<size_t>(nombreFichier));
    for (auto& n : fichier) {
        std::cin >> n.x >> n.y >> n.z;
    }

    std::vector<Vec> ponderee(static_cast<size_t>(sommets), Vec{0.0, 0.0, 0.0});
    std::vector<Vec> naive(static_cast<size_t>(sommets), Vec{0.0, 0.0, 0.0});

    for (const auto& t : triangles) {
        const Vec& a = positions[static_cast<size_t>(t.a)];
        const Vec& b = positions[static_cast<size_t>(t.b)];
        const Vec& c = positions[static_cast<size_t>(t.c)];

        Vec u{b.x - a.x, b.y - a.y, b.z - a.z};
        Vec v{c.x - a.x, c.y - a.y, c.z - a.z};
        Vec produit = produitVectoriel(u, v);

        // Pondérée : le produit tel quel, sa longueur porte l'aire du triangle.
        // Naïve : on normalise d'abord, un triangle dégénéré n'ajoute rien.
        Vec unitaire{0.0, 0.0, 0.0};
        double l = longueur(produit);
        bool utile = l > 0.00000001;
        if (utile) {
            unitaire = {produit.x / l, produit.y / l, produit.z / l};
        }

        const int coins[3] = {t.a, t.b, t.c};
        for (int coin : coins) {
            Vec& p = ponderee[static_cast<size_t>(coin)];
            p = {p.x + produit.x, p.y + produit.y, p.z + produit.z};
            if (utile) {
                Vec& n = naive[static_cast<size_t>(coin)];
                n = {n.x + unitaire.x, n.y + unitaire.y, n.z + unitaire.z};
            }
        }
    }

    double ecartDeux = 0.0;
    double ecartPonderee = 0.0;
    double ecartNaive = 0.0;

    for (int k = 0; k < sommets; k++) {
        Vec p = normaliser(ponderee[static_cast<size_t>(k)]);
        Vec n = normaliser(naive[static_cast<size_t>(k)]);

        std::cout << k << " PONDEREE " << millieme(p.x) << ' ' << millieme(p.y) << ' '
                  << millieme(p.z) << " NAIVE " << millieme(n.x) << ' ' << millieme(n.y) << ' '
                  << millieme(n.z) << '\n';

        double a = angle(p, n);
        if (a > ecartDeux) {
            ecartDeux = a;
        }

        if (nombreFichier > 0) {
            Vec f = normaliser(fichier[static_cast<size_t>(k)]);
            double ap = angle(p, f);
            double an = angle(n, f);
            if (ap > ecartPonderee) {
                ecartPonderee = ap;
            }
            if (an > ecartNaive) {
                ecartNaive = an;
            }
        }
    }

    std::cout << "ECART ENTRE LES DEUX " << static_cast<long long>(std::floor(ecartDeux + 0.5))
              << '\n';
    if (nombreFichier > 0) {
        std::cout << "ECART AU FICHIER PONDEREE " << static_cast<long long>(std::floor(ecartPonderee + 0.5))
                  << " NAIVE " << static_cast<long long>(std::floor(ecartNaive + 0.5)) << '\n';
    } else {
        std::cout << "FICHIER AUCUNE\n";
    }
    return 0;
}
