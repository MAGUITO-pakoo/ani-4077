#include <iostream>
#include <vector>

int main() {
    int k = 0;
    std::cin >> k;

    // Au départ rien n'est lié : chaque unité porte 0, et les deux caches aussi.
    int cacheTableau[4] = {0, 0, 0, 0};
    int dernierScalaire = 0;
    // L'état réel de chaque unité, tel que le cache scalaire l'a laissé.
    int reelScalaire[4] = {0, 0, 0, 0};

    long long emisesTableau = 0;
    long long emisesScalaire = 0;
    long long fausses = 0;

    for (int dessin = 1; dessin <= k; dessin++) {
        int voulu[4];
        std::cin >> voulu[0] >> voulu[1] >> voulu[2] >> voulu[3];

        int tableauDessin = 0;
        int scalaireDessin = 0;

        for (int u = 0; u < 4; u++) {
            if (voulu[u] == 0) {
                continue;
            }

            // Le cache par unité garde un identifiant par unité.
            if (cacheTableau[u] != voulu[u]) {
                cacheTableau[u] = voulu[u];
                tableauDessin++;
            }

            // Le cache scalaire ne garde que le dernier identifiant lié, quelle que soit l'unité.
            if (dernierScalaire != voulu[u]) {
                reelScalaire[u] = voulu[u];
                dernierScalaire = voulu[u];
                scalaireDessin++;
            }
        }

        emisesTableau += tableauDessin;
        emisesScalaire += scalaireDessin;

        std::cout << "DESSIN " << dessin << " TABLEAU " << tableauDessin << " SCALAIRE "
                  << scalaireDessin << '\n';

        // Après chaque dessin, on vérifie ce que les unités portent vraiment.
        for (int u = 0; u < 4; u++) {
            if (voulu[u] != 0 && reelScalaire[u] != voulu[u]) {
                std::cout << "UNITE " << u << " LIT " << reelScalaire[u] << " AU LIEU DE "
                          << voulu[u] << '\n';
                fausses++;
            }
        }
    }

    std::cout << "EMISES TABLEAU " << emisesTableau << " SCALAIRE " << emisesScalaire << '\n';
    std::cout << "FAUSSES " << fausses << '\n';
    return 0;
}
