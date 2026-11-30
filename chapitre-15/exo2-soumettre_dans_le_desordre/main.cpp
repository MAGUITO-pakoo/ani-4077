#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Objet {
    std::string nom;
    int espace = 0;  // 0 : MONDE, 1 : INTERFACE
    long long nuanceur = 0, texture = 0;
    int x0 = 0, x1 = 0;
    long long couleur = 0;
};

static std::vector<long long> dessiner(const std::vector<Objet>& ordre, int w) {
    std::vector<long long> rangee(static_cast<size_t>(w), 0);
    for (const Objet& o : ordre) {
        for (int x = o.x0; x <= o.x1; x++) rangee[static_cast<size_t>(x)] = o.couleur;
    }
    return rangee;
}

static void trier(std::vector<Objet>& v) {
    std::stable_sort(v.begin(), v.end(), [](const Objet& a, const Objet& b) {
        if (a.espace != b.espace) return a.espace < b.espace;
        if (a.nuanceur != b.nuanceur) return a.nuanceur < b.nuanceur;
        return a.texture < b.texture;
    });
}

static void afficher(const char* titre, const std::vector<long long>& r) {
    std::cout << titre;
    for (long long c : r) std::cout << ' ' << c;
    std::cout << '\n';
}

int main() {
    int w = 0, n = 0;
    std::cin >> w >> n;
    std::vector<Objet> donne(static_cast<size_t>(n));
    for (auto& o : donne) {
        std::string esp;
        std::cin >> o.nom >> esp >> o.nuanceur >> o.texture >> o.x0 >> o.x1 >> o.couleur;
        o.espace = (esp == "INTERFACE") ? 1 : 0;
    }

    // AVANT : les objets INTERFACE d'abord, puis les objets MONDE, chaque groupe dans son ordre.
    std::vector<Objet> avant;
    for (const auto& o : donne) if (o.espace == 1) avant.push_back(o);
    for (const auto& o : donne) if (o.espace == 0) avant.push_back(o);

    std::vector<Objet> actifDonne = donne, actifAvant = avant;
    trier(actifDonne);
    trier(actifAvant);

    std::vector<long long> r1 = dessiner(actifDonne, w);
    std::vector<long long> r2 = dessiner(actifAvant, w);
    std::vector<long long> r3 = dessiner(donne, w);
    std::vector<long long> r4 = dessiner(avant, w);

    afficher("ACTIF DONNE", r1);
    afficher("ACTIF AVANT", r2);
    afficher("INACTIF DONNE", r3);
    afficher("INACTIF AVANT", r4);
    std::cout << "CHANGE AVEC TRI " << (r1 != r2 ? "OUI" : "NON") << '\n';
    std::cout << "CHANGE SANS TRI " << (r3 != r4 ? "OUI" : "NON") << '\n';

    // Colonnes d'interface dont le dernier objet dessiné (rangée INACTIF AVANT) est du monde.
    std::vector<bool> couverteInterface(static_cast<size_t>(w), false);
    std::vector<int> dernier(static_cast<size_t>(w), -1);
    for (const Objet& o : avant) {
        for (int x = o.x0; x <= o.x1; x++) {
            if (o.espace == 1) couverteInterface[static_cast<size_t>(x)] = true;
            dernier[static_cast<size_t>(x)] = o.espace;
        }
    }
    int cachee = 0;
    for (int x = 0; x < w; x++) {
        if (couverteInterface[static_cast<size_t>(x)] && dernier[static_cast<size_t>(x)] == 0) cachee++;
    }
    std::cout << "INTERFACE CACHEE " << cachee << '\n';
    return 0;
}
