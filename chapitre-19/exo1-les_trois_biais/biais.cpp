#include <cmath>
#include <iostream>
#include <string>
#include <vector>

struct Fragment {
    double nx, ny, nz, lx, ly, lz, z, d;
    bool ombre; // vraie situation
};

int main() {
    int nb = 0;
    std::cin >> nb;
    // Les biais sont gardés tels qu'ils sont écrits pour les recopier à l'identique.
    std::vector<std::string> textes(static_cast<size_t>(nb));
    for (auto& t : textes) {
        std::cin >> t;
    }

    int nf = 0;
    std::cin >> nf;
    std::vector<Fragment> fragments;
    for (int i = 0; i < nf; i++) {
        Fragment f{};
        std::string etat;
        std::cin >> f.nx >> f.ny >> f.nz >> f.lx >> f.ly >> f.lz >> f.z >> f.d >> etat;
        f.ombre = (etat == "OMBRE");
        double ln = std::sqrt(f.nx * f.nx + f.ny * f.ny + f.nz * f.nz);
        double ll = std::sqrt(f.lx * f.lx + f.ly * f.ly + f.lz * f.lz);
        f.nx /= ln; f.ny /= ln; f.nz /= ln;
        f.lx /= ll; f.ly /= ll; f.lz /= ll;
        fragments.push_back(f);
    }

    if (nb == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    for (const std::string& texte : textes) {
        double biais = std::stod(texte);
        int acne = 0, peter = 0, justes = 0;
        std::string verdicts;
        for (const Fragment& f : fragments) {
            double c = -(f.nx * f.lx + f.ny * f.ly + f.nz * f.lz);
            if (c < 0.0) {
                c = 0.0;
            }
            double pente = 1.0 - c;
            double effectif = biais * (0.35 + 1.65 * pente);
            // Comparaison stricte : une égalité donne soleil.
            bool declareOmbre = (f.z - effectif) > f.d;
            verdicts += declareOmbre ? 'O' : 'S';
            if (!f.ombre && declareOmbre) {
                acne++;
            } else if (f.ombre && !declareOmbre) {
                peter++;
            } else {
                justes++;
            }
        }
        if (verdicts.empty()) {
            verdicts = "AUCUN";
        }
        std::cout << "BIAIS " << texte << " ACNE " << acne << " PETER " << peter << " JUSTES "
                  << justes << " VERDICTS " << verdicts << '\n';
    }
    return 0;
}
