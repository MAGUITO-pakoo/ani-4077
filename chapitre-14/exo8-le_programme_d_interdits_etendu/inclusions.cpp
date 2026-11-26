#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <string>
#include <vector>

int main() {
    int f = 0;
    std::cin >> f;
    std::map<std::string, std::vector<std::string>> inclus;
    for (int i = 0; i < f; i++) {
        std::string mot, nom;
        int k = 0;
        std::cin >> mot >> nom >> k;
        std::vector<std::string> liste(static_cast<size_t>(k));
        for (auto& s : liste) std::cin >> s;
        inclus[nom] = liste;
    }

    std::string mot, depart;
    int n = 0;
    std::cin >> mot >> depart >> n;
    std::vector<std::string> interdits(static_cast<size_t>(n));
    for (auto& s : interdits) std::cin >> s;

    // Parcours en largeur ; chaque fichier garde celui qui l'a atteint en premier.
    std::map<std::string, std::string> parent;
    std::set<std::string> vus{depart};
    std::queue<std::string> file;
    file.push(depart);
    while (!file.empty()) {
        std::string u = file.front();
        file.pop();
        auto it = inclus.find(u);
        if (it == inclus.end()) continue;
        for (const auto& v : it->second) {
            if (vus.count(v)) continue;
            vus.insert(v);
            parent[v] = u;
            file.push(v);
        }
    }

    long long directes = 0, cachees = 0;
    const std::vector<std::string>& directs = inclus[depart];
    for (const auto& h : interdits) {
        bool direct = false;
        for (const auto& d : directs) {
            if (d == h) direct = true;
        }
        if (direct) {
            std::cout << "DIRECT " << h << '\n';
            directes++;
        } else if (vus.count(h)) {
            std::vector<std::string> chemin;
            std::string courant = h;
            while (courant != depart) {
                chemin.push_back(courant);
                courant = parent[courant];
            }
            std::cout << "CACHEE " << h << " PAR ";
            for (size_t i = chemin.size(); i-- > 0;) {
                std::cout << chemin[i];
                if (i > 0) std::cout << " > ";
            }
            std::cout << '\n';
            cachees++;
        }
    }
    std::cout << "DIRECTES " << directes << '\n';
    std::cout << "CACHEES " << cachees << '\n';
    std::cout << "VERDICT " << (directes + cachees > 0 ? "REFUSE" : "PROPRE") << '\n';
    return 0;
}
