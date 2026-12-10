#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Vec {
    double x, y, z;
};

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

static std::string ecrire(const Vec& v) {
    return formater(v.x) + ' ' + formater(v.y) + ' ' + formater(v.z);
}

static double longueur(const Vec& v) {
    return std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

int main() {
    Vec cible{};
    double rayon = 0, vitesse = 0;
    std::string mode;
    int nombre = 0;
    std::cin >> cible.x >> cible.y >> cible.z;
    std::cin >> rayon;
    std::cin >> mode;
    std::cin >> vitesse;
    std::cin >> nombre;

    // On garde le texte de chaque instant pour le réécrire tel qu'il est donné.
    std::vector<std::string> instants(static_cast<size_t>(nombre));
    for (auto& t : instants) {
        std::cin >> t;
    }

    const double pi = std::acos(-1.0);
    const bool horizontal = (mode == "HORIZONTAL");

    int degeneres = 0;
    int retournements = 0;
    bool aReference = false;
    Vec derniere{0.0, 0.0, 0.0};

    for (const auto& texte : instants) {
        double ms = std::stod(texte);
        double a = (vitesse * ms / 1000.0) * pi / 180.0;

        Vec oeil{};
        if (horizontal) {
            oeil = {cible.x + rayon * std::cos(a), cible.y, cible.z + rayon * std::sin(a)};
        } else {
            oeil = {cible.x + rayon * std::cos(a), cible.y + rayon * std::sin(a), cible.z};
        }

        Vec avant{cible.x - oeil.x, cible.y - oeil.y, cible.z - oeil.z};
        double l = longueur(avant);
        bool degenere = true;
        Vec droite{0.0, 0.0, 0.0};

        if (l > 0.0) {
            avant = {avant.x / l, avant.y / l, avant.z / l};

            // avant x (0, 1, 0) = (-avant.z, 0, avant.x). On teste la longueur avant de normaliser.
            droite = {-avant.z, 0.0, avant.x};
            double ld = longueur(droite);
            if (ld >= 0.001) {
                droite = {droite.x / ld, droite.y / ld, droite.z / ld};
                degenere = false;
            }
        }

        if (degenere) {
            degeneres++;
            std::cout << texte << " OEIL " << ecrire(oeil) << " DEGENERE\n";
            continue;
        }

        if (aReference) {
            double scalaire =
                droite.x * derniere.x + droite.y * derniere.y + droite.z * derniere.z;
            if (scalaire < 0.0) {
                retournements++;
            }
        }
        derniere = droite;
        aReference = true;

        std::cout << texte << " OEIL " << ecrire(oeil) << " DROITE " << ecrire(droite) << '\n';
    }

    std::cout << "DEGENERES " << degeneres << '\n';
    std::cout << "RETOURNEMENTS " << retournements << '\n';
    return 0;
}
