#include <iostream>
#include <vector>

struct Compte {
    long long deplacements = 0, comparaisons = 0;
};

// Tri par insertion : chaque élément recule tant que celui d'avant a une clé strictement plus grande.
static Compte trier(std::vector<long long>& cles, std::vector<int>& ordre) {
    Compte c;
    for (size_t i = 1; i < ordre.size(); i++) {
        size_t j = i;
        while (j > 0) {
            c.comparaisons++; // y compris la comparaison qui arrête la boucle
            if (cles[static_cast<size_t>(ordre[j - 1])] > cles[static_cast<size_t>(ordre[j])]) {
                std::swap(ordre[j - 1], ordre[j]);
                c.deplacements++;
                j--;
            } else {
                break;
            }
        }
    }
    return c;
}

int main() {
    int n = 0;
    std::cin >> n;
    std::vector<long long> image1(static_cast<size_t>(n)), image2(static_cast<size_t>(n));
    for (auto& v : image1) std::cin >> v;
    for (auto& v : image2) std::cin >> v;

    // File reconstruite : on repart de l'ordre de soumission à chaque image.
    std::vector<int> ordre1(static_cast<size_t>(n));
    for (int i = 0; i < n; i++) ordre1[static_cast<size_t>(i)] = i;
    std::vector<int> ordre2 = ordre1;
    Compte c1 = trier(image1, ordre1);
    Compte c2 = trier(image2, ordre2);

    // File conservée : l'image 2 part de l'ordre trié de l'image 1, avec les clés de l'image 2.
    std::vector<int> gardee = ordre1;
    Compte c3 = trier(image2, gardee);

    std::cout << "IMAGE 1 RECONSTRUITE DEPLACEMENTS " << c1.deplacements << " COMPARAISONS "
              << c1.comparaisons << '\n';
    std::cout << "IMAGE 2 RECONSTRUITE DEPLACEMENTS " << c2.deplacements << " COMPARAISONS "
              << c2.comparaisons << '\n';
    std::cout << "IMAGE 2 CONSERVEE DEPLACEMENTS " << c3.deplacements << " COMPARAISONS "
              << c3.comparaisons << '\n';
    std::cout << "PIRE " << static_cast<long long>(n) * (n - 1) / 2 << '\n';
    return 0;
}
