#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Objet {
    std::string nom;
    uint64_t espace, materiau, cle;
};

int main() {
    std::string mode;
    int n = 0;
    std::cin >> mode >> n;
    if (n == 0) {
        std::printf("AUCUN\n");
        return 0;
    }

    const uint64_t maxProfondeur = 274877906943ULL; // 2^38 - 1
    const double plafond = 274877906943.0;
    std::vector<Objet> objets;
    long long sauts = 0;

    for (int i = 0; i < n; i++) {
        Objet o;
        unsigned long long espace, materiau;
        double profondeur;
        std::cin >> o.nom >> espace >> materiau >> profondeur;
        o.espace = espace;
        o.materiau = materiau;

        if (profondeur < 0.0) {
            profondeur = 0.0;
        }
        double milliemes = profondeur * 1000.0;
        // On sature avant de convertir, jamais après.
        if (mode == "SATURE" && milliemes > plafond) {
            milliemes = plafond;
        }
        uint64_t v = static_cast<uint64_t>(milliemes);

        o.cle = (o.espace << 62) | (o.materiau << 38) | v;

        uint64_t e = o.cle >> 62;
        uint64_t m = (o.cle >> 38) & 16777215ULL;
        uint64_t p = o.cle & maxProfondeur;
        if (e != o.espace || m != o.materiau) {
            sauts++;
        }
        std::printf("%s %016llX ESPACE %llu MATERIAU %llu PROFONDEUR %llu\n", o.nom.c_str(),
                    static_cast<unsigned long long>(o.cle), static_cast<unsigned long long>(e),
                    static_cast<unsigned long long>(m), static_cast<unsigned long long>(p));
        objets.push_back(o);
    }

    std::stable_sort(objets.begin(), objets.end(),
                     [](const Objet& a, const Objet& b) { return a.cle < b.cle; });

    std::printf("ORDRE");
    for (const Objet& o : objets) {
        std::printf(" %s", o.nom.c_str());
    }
    std::printf("\nSAUTS %lld\n", sauts);
    return 0;
}
