#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Objet {
    std::string nom;
    unsigned long long espace = 0, nuanceur = 0, texture = 0;
    unsigned long long cle = 0;
};

static bool apres(const Objet& a, const Objet& b) {
    if (a.espace != b.espace) return a.espace > b.espace;
    if (a.nuanceur != b.nuanceur) return a.nuanceur > b.nuanceur;
    return a.texture > b.texture;
}

static void afficherNoms(const char* titre, const std::vector<Objet>& v) {
    std::cout << titre;
    if (v.empty()) std::cout << " AUCUN";
    for (const auto& o : v) std::cout << ' ' << o.nom;
    std::cout << '\n';
}

int main() {
    int be = 1, bn = 1, bt = 1, n = 0;
    std::cin >> be >> bn >> bt >> n;
    std::vector<Objet> objets(static_cast<size_t>(n));
    long long debordements = 0;
    for (auto& o : objets) {
        std::cin >> o.nom >> o.espace >> o.nuanceur >> o.texture;
        const unsigned long long me = 1ULL << be, mn = 1ULL << bn, mt = 1ULL << bt;
        if (o.espace >= me || o.nuanceur >= mn || o.texture >= mt) debordements++;
        unsigned long long e = o.espace % me, nu = o.nuanceur % mn, t = o.texture % mt;
        o.cle = ((e << (bn + bt)) + (nu << bt) + t) & 0xFFFFFFFFULL;
        std::printf("%s CLE %08llx\n", o.nom.c_str(), o.cle);
    }

    // Tri à bulles sur les valeurs entières, sans arrêt anticipé.
    std::vector<Objet> bulles = objets;
    long long comparaisons = 0, echanges = 0;
    for (int i = 0; i + 1 < n; i++) {
        for (int j = 0; j <= n - 2 - i; j++) {
            comparaisons++;
            if (apres(bulles[static_cast<size_t>(j)], bulles[static_cast<size_t>(j + 1)])) {
                std::swap(bulles[static_cast<size_t>(j)], bulles[static_cast<size_t>(j + 1)]);
                echanges++;
            }
        }
    }

    std::vector<Objet> parCle = objets;
    std::stable_sort(parCle.begin(), parCle.end(),
                     [](const Objet& a, const Objet& b) { return a.cle < b.cle; });

    afficherNoms("BULLES", bulles);
    afficherNoms("CLE", parCle);
    std::cout << "COMPARAISONS " << comparaisons << " ECHANGES " << echanges << '\n';
    bool meme = true;
    for (size_t i = 0; i < bulles.size(); i++) {
        if (bulles[i].nom != parCle[i].nom) meme = false;
    }
    std::cout << "MEME ORDRE " << (meme ? "OUI" : "NON") << '\n';
    std::cout << "DEBORDEMENTS " << debordements << '\n';
    return 0;
}
