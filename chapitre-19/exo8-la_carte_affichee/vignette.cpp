#include <cmath>
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Boite {
    double x0, z0, x1, z1, h;
};

int main() {
    int n = 0, nb = 0;
    double e = 0, H = 0;
    std::cin >> n >> e >> H >> nb;

    std::vector<Boite> boites(static_cast<size_t>(nb));
    for (auto& b : boites) {
        std::cin >> b.x0 >> b.z0 >> b.x1 >> b.z1 >> b.h;
    }

    if (n <= 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    std::map<int, int> niveaux;
    std::vector<bool> vue(boites.size(), false);

    for (int j = 0; j < n; j++) {
        std::string ligne;
        for (int i = 0; i < n; i++) {
            double x = -e + (i + 0.5) * 2.0 * e / n;
            double z = -e + (j + 0.5) * 2.0 * e / n;

            // La plus haute boîte qui couvre le centre ; à égalité la première gagne.
            int gagnante = -1;
            double hauteur = 0.0;
            for (size_t k = 0; k < boites.size(); k++) {
                const Boite& b = boites[k];
                if (b.h >= H) continue; // au-dessus de la lumière : ignorée
                if (x < b.x0 || x > b.x1 || z < b.z0 || z > b.z1) continue;
                if (gagnante < 0 || b.h > boites[static_cast<size_t>(gagnante)].h) {
                    gagnante = static_cast<int>(k);
                }
            }
            if (gagnante >= 0) {
                hauteur = boites[static_cast<size_t>(gagnante)].h;
                if (hauteur < 0) hauteur = 0;
                vue[static_cast<size_t>(gagnante)] = true;
            }

            double d = (H - hauteur) / H;
            int chiffre = static_cast<int>(std::floor(d * 9.0 + 0.5));
            niveaux[chiffre]++;
            ligne += static_cast<char>('0' + chiffre);
        }
        std::cout << ligne << '\n';
    }

    std::cout << "NIVEAUX";
    for (const auto& p : niveaux) {
        std::cout << ' ' << p.first << ':' << p.second;
    }
    std::cout << '\n';

    int vues = 0;
    for (bool v : vue) {
        if (v) vues++;
    }
    std::cout << "OBJETS VUS " << vues << " SUR " << nb << '\n';
    return 0;
}
