#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Objet {
    std::string nom;
    int espace = 0;  // 0 : MONDE, 1 : INTERFACE
    long long nuanceur = 0;
    long long texture = 0;
};

int main() {
    int n = 0;
    std::cin >> n;
    if (n == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    std::vector<Objet> objets(static_cast<size_t>(n));
    for (auto& o : objets) {
        std::string esp;
        std::cin >> o.nom >> esp >> o.nuanceur >> o.texture;
        o.espace = (esp == "INTERFACE") ? 1 : 0;
    }

    std::vector<int> ordre(static_cast<size_t>(n));
    for (int i = 0; i < n; i++) ordre[static_cast<size_t>(i)] = i;
    std::stable_sort(ordre.begin(), ordre.end(), [&](int a, int b) {
        const Objet& x = objets[static_cast<size_t>(a)];
        const Objet& y = objets[static_cast<size_t>(b)];
        if (x.espace != y.espace) return x.espace < y.espace;
        if (x.nuanceur != y.nuanceur) return x.nuanceur < y.nuanceur;
        return x.texture < y.texture;
    });

    std::vector<int> rang(static_cast<size_t>(n));
    for (int b = 0; b < n; b++) rang[static_cast<size_t>(ordre[static_cast<size_t>(b)])] = b;

    for (int i = 0; i < n; i++) {
        int b = rang[static_cast<size_t>(i)];
        long long teinte = (n == 1) ? 0 : static_cast<long long>(b) * 100 / (n - 1);
        std::cout << objets[static_cast<size_t>(i)].nom << " SANS " << i << " AVEC " << b
                  << " TEINTE " << teinte << '\n';
    }

    int sauts = 0;
    for (int i = 0; i + 1 < n; i++) {
        if (rang[static_cast<size_t>(i + 1)] != rang[static_cast<size_t>(i)] + 1) sauts++;
    }
    std::cout << "SAUTS " << sauts << '\n';
    std::cout << "DERNIER " << objets[static_cast<size_t>(ordre[static_cast<size_t>(n - 1)])].nom << '\n';
    return 0;
}
