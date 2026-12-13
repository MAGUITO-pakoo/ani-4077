#include <cstdio>
#include <iostream>
#include <string>

int main() {
    int k = 0;
    std::cin >> k;

    for (int i = 0; i < k; i++) {
        long long objets = 0, materiaux = 0, valeurs = 0, textures = 0;
        std::string ordre;
        std::cin >> objets >> materiaux >> valeurs >> textures >> ordre;

        // Avant : par objet, un appel pour la matrice, un par valeur, un par texture.
        long long avant = objets * (1 + valeurs + textures);

        // Après : une matrice par objet, plus un appel à chaque changement de bloc.
        // L'objet j porte le matériau j modulo P.
        long long changements = 0;
        if (objets > 0) {
            if (ordre == "TRI") {
                // Regroupés par matériau : un changement par matériau réellement employé.
                changements = (objets < materiaux) ? objets : materiaux;
            } else if (materiaux == 1) {
                // Un seul matériau : un seul changement, au premier objet.
                changements = 1;
            } else {
                // Dans l'ordre de soumission, deux objets voisins ont toujours des matériaux différents.
                changements = objets;
            }
        }
        long long apres = objets + changements;

        std::cout << "SCENE " << objets << ' ' << materiaux << " AVANT " << avant << " APRES "
                  << apres << " GAIN ";
        if (apres == 0) {
            std::cout << "AUCUN\n";
        } else {
            char tampon[64];
            std::snprintf(tampon, sizeof(tampon), "%.2f",
                          static_cast<double>(avant) / static_cast<double>(apres));
            std::cout << tampon << '\n';
        }
    }
    return 0;
}
