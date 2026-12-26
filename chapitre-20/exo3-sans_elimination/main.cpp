#include <algorithm>
#include <iostream>
#include <vector>

struct Materiau {
    long long nuanceur, t[3];
};

struct Objet {
    int materiau;
    long long maillage;
    double profondeur;
    int visible;
};

struct Compte {
    long long dessins, demandees, emises;
};

static Compte compter(const std::vector<Objet>& objets, const std::vector<Materiau>& mats) {
    // File triée de façon stable : matériau, puis profondeur.
    std::vector<Objet> file = objets;
    std::stable_sort(file.begin(), file.end(), [](const Objet& a, const Objet& b) {
        if (a.materiau != b.materiau) return a.materiau < b.materiau;
        return a.profondeur < b.profondeur;
    });

    long long dessins = static_cast<long long>(file.size());
    long long emises = 0;
    // Le cache ne retient rien au début ; les identifiants valent au moins 1.
    long long nuanceur = 0, textures[3] = {0, 0, 0}, maillage = 0;

    for (const Objet& o : file) {
        const Materiau& m = mats[static_cast<size_t>(o.materiau)];
        if (m.nuanceur != nuanceur) {
            nuanceur = m.nuanceur;
            emises++;
        }
        // Chaque unité de texture a son propre cache.
        for (int u = 0; u < 3; u++) {
            if (m.t[u] != textures[u]) {
                textures[u] = m.t[u];
                emises++;
            }
        }
        if (o.maillage != maillage) {
            maillage = o.maillage;
            emises++;
        }
    }
    // La liaison de cible compte dans les demandes, jamais dans les émissions.
    return {dessins, 1 + 5 * dessins, emises};
}

int main() {
    int m = 0;
    std::cin >> m;
    std::vector<Materiau> mats(static_cast<size_t>(m));
    for (auto& x : mats) {
        std::cin >> x.nuanceur >> x.t[0] >> x.t[1] >> x.t[2];
    }

    int o = 0;
    std::cin >> o;
    std::vector<Objet> tous, visibles;
    for (int i = 0; i < o; i++) {
        Objet ob{};
        std::cin >> ob.materiau >> ob.maillage >> ob.profondeur >> ob.visible;
        tous.push_back(ob);
        if (ob.visible == 1) {
            visibles.push_back(ob);
        }
    }

    Compte sans = compter(tous, mats);
    Compte avec = compter(visibles, mats);

    std::cout << "SANS DESSINS " << sans.dessins << " DEMANDEES " << sans.demandees << " EMISES "
              << sans.emises << '\n';
    std::cout << "AVEC DESSINS " << avec.dessins << " DEMANDEES " << avec.demandees << " EMISES "
              << avec.emises << '\n';
    std::cout << "GAIN DESSINS " << sans.dessins - avec.dessins << " DEMANDEES "
              << sans.demandees - avec.demandees << " EMISES " << sans.emises - avec.emises
              << '\n';
    return 0;
}
