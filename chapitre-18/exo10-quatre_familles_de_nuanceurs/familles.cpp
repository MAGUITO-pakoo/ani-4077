#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Materiau {
    int nuanceur;
    int couleur;
};

struct Objet {
    int estInterface; // 0 monde, 1 estInterface
    int materiau;
    int ordre; // ordre de soumission, pour garder la stabilité
};

static void afficher(const char* nom, const std::vector<Objet>& objets,
                     const std::vector<Materiau>& materiaux) {
    long long m = 0, s = 0, t = 0;
    for (size_t i = 0; i < objets.size(); i++) {
        const Materiau& cur = materiaux[objets[i].materiau];
        if (i == 0) {
            m++;
            s++;
            t++;
            continue;
        }
        const Materiau& prec = materiaux[objets[i - 1].materiau];
        if (objets[i].materiau != objets[i - 1].materiau) m++;
        if (cur.nuanceur != prec.nuanceur) s++;
        if (cur.couleur != prec.couleur) t++;
    }
    std::cout << nom << " MATERIAUX " << m << " NUANCEURS " << s << " TEXTURES " << t << '\n';
}

int main() {
    int m = 0;
    std::cin >> m;
    std::vector<Materiau> materiaux(static_cast<size_t>(m));
    for (auto& mat : materiaux) {
        std::string nom;
        std::cin >> nom >> mat.nuanceur >> mat.couleur;
    }

    int o = 0;
    std::cin >> o;
    std::vector<Objet> objets;
    long long refuses = 0;
    for (int i = 0; i < o; i++) {
        std::string espace;
        long long num = 0;
        std::cin >> espace >> num;
        // Un matériau inconnu est refusé et compté, jamais dessiné.
        if (num < 0 || num >= m) {
            refuses++;
            continue;
        }
        objets.push_back({espace == "INTERFACE" ? 1 : 0, static_cast<int>(num),
                          static_cast<int>(objets.size())});
    }

    std::cout << "REFUSES " << refuses << '\n';
    afficher("SANS-TRI", objets, materiaux);

    // stable_sort garde l'ordre de soumission à égalité.
    std::vector<Objet> parMateriau = objets;
    std::stable_sort(parMateriau.begin(), parMateriau.end(), [](const Objet& a, const Objet& b) {
        if (a.estInterface != b.estInterface) return a.estInterface < b.estInterface;
        return a.materiau < b.materiau;
    });
    afficher("MATERIAU", parMateriau, materiaux);

    std::vector<Objet> parNuanceur = objets;
    std::stable_sort(parNuanceur.begin(), parNuanceur.end(), [&](const Objet& a, const Objet& b) {
        if (a.estInterface != b.estInterface) return a.estInterface < b.estInterface;
        int sa = materiaux[a.materiau].nuanceur, sb = materiaux[b.materiau].nuanceur;
        if (sa != sb) return sa < sb;
        return a.materiau < b.materiau;
    });
    afficher("NUANCEUR", parNuanceur, materiaux);
    return 0;
}
