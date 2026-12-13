#include <iostream>
#include <map>
#include <string>

// Les octets d'une image RGBA, avec la chaîne des mipmaps jusqu'au niveau 1 x 1 compris.
static long long octetsImage(long long largeur, long long hauteur, bool mipmaps) {
    long long total = largeur * hauteur * 4;
    if (mipmaps) {
        while (largeur > 1 || hauteur > 1) {
            largeur = (largeur / 2 > 1) ? largeur / 2 : 1;
            hauteur = (hauteur / 2 > 1) ? hauteur / 2 : 1;
            total += largeur * hauteur * 4;
        }
    }
    return total;
}

int main() {
    int n = 0;
    std::cin >> n;

    // Le nom reconnaît une image, la casse compte. On retient l'usage de la première pose.
    std::map<std::string, std::string> posees;

    long long couleurs = 0, donnees = 0, reemplois = 0, conflits = 0;
    long long octets = 0, estime = 0;

    for (int k = 1; k <= n; k++) {
        std::string nom, usage;
        long long largeur = 0, hauteur = 0;
        int mipmaps = 0;
        std::cin >> nom >> usage >> largeur >> hauteur >> mipmaps;

        auto trouvee = posees.find(nom);
        if (trouvee != posees.end()) {
            if (trouvee->second == usage) {
                reemplois++;
                std::cout << k << " REEMPLOI " << nom << '\n';
            } else {
                conflits++;
                std::cout << k << " CONFLIT " << nom << " DEJA " << trouvee->second << '\n';
            }
            continue;
        }

        posees[nom] = usage;
        bool couleur = (usage == "COULEUR");
        if (couleur) {
            couleurs++;
        } else {
            donnees++;
        }

        long long exact = octetsImage(largeur, hauteur, mipmaps != 0);
        long long base = largeur * hauteur * 4;
        long long approx = (mipmaps != 0) ? base + base / 3 : base;
        octets += exact;
        estime += approx;

        std::cout << k << " NOUVELLE " << nom << ' ' << (couleur ? "SRGB" : "LINEAIRE") << ' '
                  << exact << '\n';
    }

    std::cout << "POSEES " << posees.size() << " COULEURS " << couleurs << " DONNEES " << donnees
              << " REEMPLOIS " << reemplois << " CONFLITS " << conflits << '\n';
    std::cout << "OCTETS " << octets << " ESTIME " << estime << '\n';
    return 0;
}
