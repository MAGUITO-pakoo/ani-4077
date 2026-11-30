#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

struct Compteurs {
    long long recherches = 0, cache = 0, envois = 0;
};

struct Dessin {
    std::string nuanceur;
    std::vector<std::string> uniformes;
};

static Compteurs rejouer(const std::map<std::string, std::set<std::string>>& declares,
                         const std::vector<Dessin>& dessins, const std::vector<int>& images,
                         bool toujours) {
    Compteurs c;
    std::set<std::pair<std::string, std::string>> connus;
    auto poser = [&](const std::string& nuanceur, const std::string& nom) {
        auto cle = std::make_pair(nuanceur, nom);
        if (connus.count(cle)) {
            c.cache++;
        } else {
            c.recherches++;
            connus.insert(cle);
        }
        auto it = declares.find(nuanceur);
        if (it != declares.end() && it->second.count(nom)) c.envois++;
    };
    for (int debogage : images) {
        for (const Dessin& d : dessins) {
            for (const auto& u : d.uniformes) poser(d.nuanceur, u);
            if (toujours || debogage == 1) poser(d.nuanceur, "uRang");
        }
    }
    return c;
}

static void afficher(const char* nom, const Compteurs& c) {
    std::cout << nom << " RECHERCHES " << c.recherches << " CACHE " << c.cache << " ENVOIS "
              << c.envois << '\n';
}

int main() {
    int s = 0;
    std::cin >> s;
    std::map<std::string, std::set<std::string>> declares;
    for (int i = 0; i < s; i++) {
        std::string nom;
        int k = 0;
        std::cin >> nom >> k;
        std::set<std::string>& ens = declares[nom];
        for (int j = 0; j < k; j++) {
            std::string u;
            std::cin >> u;
            ens.insert(u);
        }
    }

    int n = 0;
    std::cin >> n;
    std::vector<Dessin> dessins(static_cast<size_t>(n));
    for (auto& d : dessins) {
        int m = 0;
        std::cin >> d.nuanceur >> m;
        d.uniformes.resize(static_cast<size_t>(m));
        for (auto& u : d.uniformes) std::cin >> u;
    }

    int f = 0;
    std::cin >> f;
    std::vector<int> images(static_cast<size_t>(f));
    for (auto& x : images) std::cin >> x;

    Compteurs a = rejouer(declares, dessins, images, true);
    Compteurs b = rejouer(declares, dessins, images, false);
    Compteurs e;
    e.recherches = a.recherches - b.recherches;
    e.cache = a.cache - b.cache;
    e.envois = a.envois - b.envois;
    afficher("TOUJOURS", a);
    afficher("CONDITIONNEL", b);
    afficher("ECONOMIE", e);
    return 0;
}
