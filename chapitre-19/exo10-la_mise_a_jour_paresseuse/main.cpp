#include <iostream>
#include <string>
#include <vector>

int main() {
    long long images = 0, objets = 0;
    int e = 0;
    std::cin >> images >> objets >> e;

    std::vector<bool> refaite(static_cast<size_t>(images), false);
    refaite[0] = true; // la carte est toujours faite à l'image 0

    for (int k = 0; k < e; k++) {
        long long a, b;
        std::string quoi;
        std::cin >> a >> b >> quoi;
        if (quoi == "INTERFACE" || a > b) {
            continue; // l'interface n'entre pas dans la passe d'ombre
        }
        if (a < 0) a = 0;
        if (b > images - 1) b = images - 1;
        for (long long i = a; i <= b; i++) {
            refaite[static_cast<size_t>(i)] = true;
        }
    }

    long long cartes = 0;
    std::string liste;
    for (long long i = 0; i < images;) {
        if (!refaite[static_cast<size_t>(i)]) {
            i++;
            continue;
        }
        long long j = i;
        while (j + 1 < images && refaite[static_cast<size_t>(j + 1)]) {
            j++;
        }
        cartes += j - i + 1;
        liste += ' ';
        liste += std::to_string(i);
        if (j > i) {
            liste += '-';
            liste += std::to_string(j);
        }
        i = j + 1;
    }

    std::cout << "IMAGES" << liste << '\n';
    std::cout << "CARTES " << cartes << '\n';
    std::cout << "DESSINS OMBRE " << cartes * objets << '\n';
    std::cout << "SANS PARESSE " << images * objets << '\n';
    std::cout << "ECONOMIE " << (images - cartes) * 100 / images << '\n';
    return 0;
}
