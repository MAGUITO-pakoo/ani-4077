#include <cmath>
#include <iostream>
#include <string>
#include <vector>

int main() {
    double g = 0;
    int e = 0;
    std::cin >> g >> e;
    // Les expositions sont gardées telles qu'elles sont écrites.
    std::vector<std::string> textes(static_cast<size_t>(e));
    for (auto& t : textes) {
        std::cin >> t;
    }
    int v = 0;
    std::cin >> v;
    std::vector<int> octets(static_cast<size_t>(v));
    for (auto& b : octets) {
        std::cin >> b;
    }

    if (e == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    auto sortie = [&](int b, double expo) {
        double c = b / 255.0 * expo;
        c = c / (1.0 + c);
        c = std::pow(c, 1.0 / g);
        return static_cast<int>(std::floor(c * 255.0 + 0.5));
    };

    for (const std::string& t : textes) {
        double expo = std::stod(t);
        if (expo < 0.0) {
            std::cout << "EXPO " << t << " INVALIDE\n";
            continue;
        }
        std::cout << "EXPO " << t << " SORTIES";
        if (v == 0) {
            std::cout << " AUCUNE";
        }
        for (int b : octets) {
            std::cout << ' ' << sortie(b, expo);
        }
        // Le plus clair est toujours celui de l'octet 255, présent ou non dans la liste.
        int plusClair = sortie(255, expo);
        std::cout << " PLUS CLAIR " << plusClair << " BLANC " << (plusClair == 255 ? "OUI" : "NON")
                  << '\n';
    }
    return 0;
}
