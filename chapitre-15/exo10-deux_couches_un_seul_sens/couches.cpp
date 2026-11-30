#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

static std::string couche(const std::string& chemin) {
    size_t p = chemin.find('/');
    return p == std::string::npos ? chemin : chemin.substr(0, p);
}

int main() {
    int f = 0;
    std::cin >> f;
    std::vector<std::string> chemins(static_cast<size_t>(f));
    std::vector<std::vector<std::string>> inclus(static_cast<size_t>(f));
    std::set<std::string> tetes;
    for (int i = 0; i < f; i++) {
        int k = 0;
        std::cin >> chemins[static_cast<size_t>(i)] >> k;
        inclus[static_cast<size_t>(i)].resize(static_cast<size_t>(k));
        for (auto& s : inclus[static_cast<size_t>(i)]) std::cin >> s;
        tetes.insert(chemins[static_cast<size_t>(i)]);
    }

    std::vector<std::string> couches;
    std::map<std::string, size_t> index;
    for (const auto& c : chemins) {
        std::string nom = couche(c);
        if (!index.count(nom)) {
            index[nom] = couches.size();
            couches.push_back(nom);
        }
    }

    const size_t l = couches.size();
    std::vector<std::vector<bool>> dep(l, std::vector<bool>(l, false));
    long long croisements = 0;
    for (size_t i = 0; i < chemins.size(); i++) {
        size_t ci = index[couche(chemins[i])];
        for (const auto& inc : inclus[i]) {
            if (!tetes.count(inc)) continue;  // extérieur au projet
            size_t cj = index[couche(inc)];
            if (cj != ci) {
                dep[ci][cj] = true;
                croisements++;
            }
        }
    }

    std::vector<std::string> seules;
    for (size_t i = 0; i < l; i++) {
        std::cout << couches[i] << " DEPEND DE";
        bool aucune = true;
        for (size_t j = 0; j < l; j++) {
            if (dep[i][j]) {
                std::cout << ' ' << couches[j];
                aucune = false;
            }
        }
        if (aucune) {
            std::cout << " AUCUNE";
            seules.push_back(couches[i]);
        }
        std::cout << '\n';
    }

    std::cout << "SEULES";
    if (seules.empty()) std::cout << " AUCUNE";
    for (const auto& s : seules) std::cout << ' ' << s;
    std::cout << '\n';

    // Fermeture transitive : un cycle si une couche revient à elle-même.
    std::vector<std::vector<bool>> atteint = dep;
    for (size_t k = 0; k < l; k++)
        for (size_t i = 0; i < l; i++)
            for (size_t j = 0; j < l; j++)
                if (atteint[i][k] && atteint[k][j]) atteint[i][j] = true;
    bool cycle = false;
    for (size_t i = 0; i < l; i++) if (atteint[i][i]) cycle = true;

    std::cout << "SENS UNIQUE " << (cycle ? "NON" : "OUI") << '\n';
    std::cout << "CROISEMENTS " << croisements << '\n';
    return 0;
}
