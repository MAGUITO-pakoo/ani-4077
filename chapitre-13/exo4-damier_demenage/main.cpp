#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Fichier {
    std::string nom;
    int g = 0;
    int porte = 0;
    std::vector<std::string> inclus;
};

static bool finitParH(const std::string& s) {
    return s.size() > 2 && s.compare(s.size() - 2, 2, ".h") == 0;
}

int main() {
    int f = 0;
    std::cin >> f;
    std::vector<Fichier> fichiers(static_cast<size_t>(f));
    std::map<std::string, int> index;
    for (int i = 0; i < f; i++) {
        Fichier& fi = fichiers[static_cast<size_t>(i)];
        int k = 0;
        std::cin >> fi.nom >> fi.g >> fi.porte >> k;
        fi.inclus.resize(static_cast<size_t>(k));
        for (auto& s : fi.inclus) std::cin >> s;
        index[fi.nom] = i;
    }

    // Voisins : inclusions, puis X.h -> X.cpp. Les noms absents sont ignorés.
    std::vector<std::vector<int>> voisins(static_cast<size_t>(f));
    for (int i = 0; i < f; i++) {
        const Fichier& fi = fichiers[static_cast<size_t>(i)];
        for (const auto& s : fi.inclus) {
            auto it = index.find(s);
            if (it != index.end()) voisins[static_cast<size_t>(i)].push_back(it->second);
        }
        if (finitParH(fi.nom)) {
            std::string impl = fi.nom.substr(0, fi.nom.size() - 2) + ".cpp";
            auto it = index.find(impl);
            if (it != index.end()) voisins[static_cast<size_t>(i)].push_back(it->second);
        }
    }

    int fuites = 0, libres = 0;
    for (int i = 0; i < f; i++) {
        const Fichier& fi = fichiers[static_cast<size_t>(i)];
        if (fi.porte == 1) {
            std::cout << fi.nom << " PORTE\n";
            continue;
        }
        if (fi.g > 0) {
            std::cout << fi.nom << " PARLE " << fi.g << '\n';
            continue;
        }

        std::vector<bool> vu(static_cast<size_t>(f), false);
        std::vector<int> front{i};
        vu[static_cast<size_t>(i)] = true;
        int dist = 0;
        int cible = -1;
        while (!front.empty() && cible < 0) {
            std::vector<int> suivant;
            for (int u : front) {
                for (int v : voisins[static_cast<size_t>(u)]) {
                    if (vu[static_cast<size_t>(v)]) continue;
                    if (fichiers[static_cast<size_t>(v)].porte == 1) continue;  // jamais d'entrée
                    vu[static_cast<size_t>(v)] = true;
                    suivant.push_back(v);
                }
            }
            dist++;
            for (int v : suivant) {
                if (fichiers[static_cast<size_t>(v)].g > 0 && (cible < 0 || v < cible)) cible = v;
            }
            front = suivant;
        }

        if (cible >= 0) {
            std::cout << fi.nom << " FUITE " << dist << ' ' << fichiers[static_cast<size_t>(cible)].nom << '\n';
            fuites++;
        } else {
            std::cout << fi.nom << " LIBRE\n";
            libres++;
        }
    }
    std::cout << "FUITES " << fuites << '\n';
    std::cout << "LIBRES " << libres << '\n';
    return 0;
}
