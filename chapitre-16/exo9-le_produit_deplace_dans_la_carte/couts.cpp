#include <iostream>
#include <string>
#include <vector>

struct Facon {
    std::string nom;
    long long cpu;
    long long gpu;
    long long cout;
};

int main() {
    long long poids = 1;
    int lignes = 0;
    std::cin >> poids;
    std::cin >> lignes;

    for (int i = 0; i < lignes; i++) {
        long long objets = 0, sommets = 0;
        std::cin >> objets >> sommets;

        std::vector<Facon> facons(3);

        // Le processeur fait le dernier produit par objet (64), la carte un produit matrice
        // fois vecteur par sommet (16).
        facons[0].nom = "PROCESSEUR";
        facons[0].cpu = 64 + 192 * objets;
        facons[0].gpu = 16 * objets * sommets;

        // Le nuanceur écrit (uVP * uModele) * p : un produit de matrices, puis un produit par vecteur.
        facons[1].nom = "CARTE-GAUCHE";
        facons[1].cpu = 64 + 128 * objets;
        facons[1].gpu = 80 * objets * sommets;

        // Le nuanceur écrit uVP * (uModele * p) : deux produits par vecteur.
        facons[2].nom = "CARTE-DROITE";
        facons[2].cpu = 64 + 128 * objets;
        facons[2].gpu = 32 * objets * sommets;

        // Tout se calcule en 64 bits : ces coûts dépassent deux milliards.
        for (auto& f : facons) {
            f.cout = poids * f.cpu + f.gpu;
        }

        long long plusPetit = facons[0].cout;
        for (const auto& f : facons) {
            if (f.cout < plusPetit) {
                plusPetit = f.cout;
            }
        }
        int gagnants = 0;
        std::string nomGagnant;
        for (const auto& f : facons) {
            if (f.cout == plusPetit) {
                gagnants++;
                nomGagnant = f.nom;
            }
        }

        std::cout << "SCENE " << objets << ' ' << sommets << '\n';
        for (const auto& f : facons) {
            std::cout << f.nom << " CPU " << f.cpu << " GPU " << f.gpu << " COUT " << f.cout << '\n';
        }
        if (gagnants > 1) {
            std::cout << "GAGNANT EGALITE\n";
        } else {
            std::cout << "GAGNANT " << nomGagnant << '\n';
        }
    }
    return 0;
}
