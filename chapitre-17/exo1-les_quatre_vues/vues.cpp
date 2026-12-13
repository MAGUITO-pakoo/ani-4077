#include <cmath>
#include <iostream>
#include <set>
#include <tuple>
#include <vector>
#include <map>

struct Vec {
    double x, y, z;
};

struct Sommet {
    Vec position;
    Vec normale;
    double u, v;
    Vec tangente;
    int texel[3];
};

struct Couleur {
    int r, v, b;
    bool operator==(const Couleur& autre) const {
        return r == autre.r && v == autre.v && b == autre.b;
    }
};

static Vec normaliser(const Vec& a) {
    double l = std::sqrt(a.x * a.x + a.y * a.y + a.z * a.z);
    return {a.x / l, a.y / l, a.z / l};
}

// Une composante entre 0 et 1 s'écrit sur 255 par plancher(c * 255 + 0,5).
static int octet(double c) {
    return static_cast<int>(std::floor(c * 255.0 + 0.5));
}

static double partieFractionnaire(double x) {
    return x - std::floor(x);
}

static void ecrire(const Couleur& c) {
    std::cout << c.r << ' ' << c.v << ' ' << c.b;
}

int main() {
    int n = 0;
    std::cin >> n;

    if (n == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    std::vector<Sommet> sommets(static_cast<size_t>(n));
    for (auto& s : sommets) {
        std::cin >> s.position.x >> s.position.y >> s.position.z;
        std::cin >> s.normale.x >> s.normale.y >> s.normale.z;
        std::cin >> s.u >> s.v;
        std::cin >> s.tangente.x >> s.tangente.y >> s.tangente.z;
        std::cin >> s.texel[0] >> s.texel[1] >> s.texel[2];
    }

    // La lumière de la vue TEXTURE, divisée par sa longueur.
    const Vec lumiere = normaliser({0.4, 0.8, 0.5});

    // Pour chaque position, la liste des couleurs de la vue NORMALES.
    std::map<std::tuple<double, double, double>, std::vector<Couleur>> parPosition;

    for (int k = 0; k < n; k++) {
        const Sommet& s = sommets[static_cast<size_t>(k)];

        Vec nor = normaliser(s.normale);
        Vec tan = normaliser(s.tangente);

        Couleur normales{octet(nor.x * 0.5 + 0.5), octet(nor.y * 0.5 + 0.5), octet(nor.z * 0.5 + 0.5)};
        Couleur tangentes{octet(tan.x * 0.5 + 0.5), octet(tan.y * 0.5 + 0.5), octet(tan.z * 0.5 + 0.5)};
        Couleur uv{octet(partieFractionnaire(s.u)), octet(partieFractionnaire(s.v)), octet(0.25)};

        double j = nor.x * lumiere.x + nor.y * lumiere.y + nor.z * lumiere.z;
        if (j < 0.0) {
            j = 0.0;
        }
        double facteur = 0.35 + 0.65 * j;
        Couleur texture{static_cast<int>(std::floor(s.texel[0] * facteur + 0.5)),
                        static_cast<int>(std::floor(s.texel[1] * facteur + 0.5)),
                        static_cast<int>(std::floor(s.texel[2] * facteur + 0.5))};

        std::cout << k << " NORMALES ";
        ecrire(normales);
        std::cout << " UV ";
        ecrire(uv);
        std::cout << " TANGENTES ";
        ecrire(tangentes);
        std::cout << " TEXTURE ";
        ecrire(texture);
        std::cout << '\n';

        parPosition[std::make_tuple(s.position.x, s.position.y, s.position.z)].push_back(normales);
    }

    // Une arête vive : une position dont les sommets n'ont pas tous la même couleur NORMALES.
    int aretes = 0;
    for (const auto& entree : parPosition) {
        const auto& couleurs = entree.second;
        for (const auto& c : couleurs) {
            if (!(c == couleurs.front())) {
                aretes++;
                break;
            }
        }
    }

    std::cout << "POSITIONS " << parPosition.size() << " SOMMETS " << n << '\n';
    std::cout << "ARETES VIVES " << aretes << '\n';
    return 0;
}
