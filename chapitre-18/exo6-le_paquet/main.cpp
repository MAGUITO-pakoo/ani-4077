#include <iostream>
#include <string>

int main() {
    long long largeur = 0, hauteur = 0, limite = 0, extra = 0;
    std::cin >> largeur >> hauteur >> limite >> extra;

    int n = 0;
    std::cin >> n;

    if (n == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    // Chaque image est rangée en RGBA, sans mipmaps.
    const long long octetsParImage = largeur * hauteur * 4;

    long long economie = 0;
    long long sauves = 0;

    for (int i = 0; i < n; i++) {
        std::string nom;
        long long c = 0, v = 0, g = 0;
        std::cin >> nom >> c >> v >> g;

        long long imagesAvant = c + v + g;
        long long unitesAvant = imagesAvant + extra;
        long long octetsAvant = imagesAvant * octetsParImage;

        // Les niveaux de gris se rangent par trois : g / 3 arrondi à l'entier supérieur.
        long long imagesPaquet = c + v + (g + 2) / 3;
        long long unitesPaquet = imagesPaquet + extra;
        long long octetsPaquet = imagesPaquet * octetsParImage;

        bool tientAvant = unitesAvant <= limite;
        bool tientPaquet = unitesPaquet <= limite;

        economie += octetsAvant - octetsPaquet;
        if (!tientAvant && tientPaquet) {
            sauves++;
        }

        std::cout << nom << " AVANT " << unitesAvant << ' ' << octetsAvant
                  << (tientAvant ? " TIENT" : " DEBORDE") << " PAQUET " << unitesPaquet << ' '
                  << octetsPaquet << (tientPaquet ? " TIENT" : " DEBORDE") << '\n';
    }

    std::cout << "ECONOMIE " << economie << '\n';
    std::cout << "SAUVES " << sauves << '\n';
    return 0;
}
