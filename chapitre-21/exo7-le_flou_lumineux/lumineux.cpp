#include <algorithm>
#include <iostream>

int main() {
    int k = 0;
    std::cin >> k;
    if (k == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    for (int i = 0; i < k; i++) {
        long long L, H, d, F;
        std::cin >> L >> H >> d >> F;
        std::cout << "CONFIG " << L << ' ' << H << ' ' << d << ' ' << F;
        if (d < 1 || F < 0) {
            std::cout << " INVALIDE\n";
            continue;
        }

        // La scène : 4 octets de couleur et 2 de profondeur.
        long long scene = L * H * 6;
        // Une cible réduite : au moins 1 sur 1, 4 octets par pixel, sans profondeur.
        long long rl = std::max(1LL, L / d), rh = std::max(1LL, H / d);
        long long reduite = rl * rh * 4;

        // Scène + seuil + F flous + passe finale. Deux cibles réduites dès qu'il y a un flou.
        long long passes = 3 + F;
        long long reduites = (F == 0) ? 1 : 2;
        long long cibles = 1 + reduites;
        long long octets = scene + reduites * reduite;
        long long surcout = (scene == 0) ? 0 : (octets - scene) * 100 / scene;

        std::cout << " PASSES " << passes << " CIBLES " << cibles << " OCTETS " << octets
                  << " SURCOUT " << surcout << '\n';
    }
    return 0;
}
