#include <algorithm>
#include <iostream>
#include <set>
#include <string>
#include <vector>

struct Objet {
    std::string nom;
    int espace = 0;
    long long nuanceur = 0, texture = 0;
};

struct Emissions {
    long long programmes = 0, textures = 0, tableau = 0;
    long long total() const { return programmes + textures + tableau; }
};

static Emissions compter(const std::vector<Objet>& ordre) {
    Emissions e;
    long long p = 0, t = 0, m = 0;
    for (const Objet& o : ordre) {
        if (o.nuanceur != p) { e.programmes++; p = o.nuanceur; }
        if (o.texture != t) { e.textures++; t = o.texture; }
        if (1 != m) { e.tableau++; m = 1; }
    }
    return e;
}

static void afficher(const char* nom, long long demandees, const Emissions& e) {
    std::cout << nom << " DEMANDEES " << demandees << " EMISES " << e.total() << " PROGRAMMES "
              << e.programmes << " TEXTURES " << e.textures << '\n';
}

int main() {
    int n = 0;
    std::cin >> n;
    std::vector<Objet> objets(static_cast<size_t>(n));
    for (auto& o : objets) {
        std::string esp;
        std::cin >> o.nom >> esp >> o.nuanceur >> o.texture;
        o.espace = (esp == "INTERFACE") ? 1 : 0;
    }

    std::vector<Objet> trie = objets;
    std::stable_sort(trie.begin(), trie.end(), [](const Objet& a, const Objet& b) {
        if (a.espace != b.espace) return a.espace < b.espace;
        if (a.nuanceur != b.nuanceur) return a.nuanceur < b.nuanceur;
        return a.texture < b.texture;
    });

    const long long demandees = 1 + 3LL * n;
    Emissions immediat = compter(objets);
    Emissions differe = compter(trie);

    std::set<long long> progs, texs;
    for (const auto& o : objets) {
        progs.insert(o.nuanceur);
        texs.insert(o.texture);
    }

    afficher("IMMEDIAT", demandees, immediat);
    afficher("DIFFERE", demandees, differe);
    std::cout << "DISTINCTS PROGRAMMES " << progs.size() << " TEXTURES " << texs.size() << '\n';
    bool plancher = (differe.programmes == static_cast<long long>(progs.size()) &&
                     differe.textures == static_cast<long long>(texs.size()));
    std::cout << "PLANCHER ATTEINT " << (plancher ? "OUI" : "NON") << '\n';

    long long monde = 0;
    bool vuInterface = false;
    for (const auto& o : objets) {
        if (o.espace == 1) vuInterface = true;
        else if (vuInterface) monde++;
    }
    std::cout << "INTERFACE AVANT MONDE " << monde << '\n';
    return 0;
}
