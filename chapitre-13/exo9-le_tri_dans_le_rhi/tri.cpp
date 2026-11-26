#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Commande {
    std::string nom;
    long long p = 0, t = 0, x0 = 0, x1 = 0, z = 0, couleur = 0;
};

static long long compterLiaisons(const std::vector<Commande>& cmds) {
    long long prog = 0, tex = 0, tab = 0, emises = 0;
    for (const Commande& c : cmds) {
        if (c.p != prog) { emises++; prog = c.p; }
        if (c.t != tex) { emises++; tex = c.t; }
        if (1 != tab) { emises++; tab = 1; }
    }
    return emises;
}

struct Pixel {
    long long couleur = 0;
    long long profondeur = 100;
};

static std::vector<Pixel> dessiner(const std::vector<Commande>& cmds, long long w, long long test) {
    std::vector<Pixel> rangee(static_cast<size_t>(w));
    for (const Commande& c : cmds) {
        for (long long x = c.x0; x <= c.x1; x++) {
            Pixel& px = rangee[static_cast<size_t>(x)];
            if (test == 1 && !(c.z < px.profondeur)) continue;
            px.couleur = c.couleur;
            px.profondeur = c.z;
        }
    }
    return rangee;
}

int main() {
    long long w = 0, test = 0, n = 0;
    std::cin >> w >> test >> n;
    std::vector<Commande> soumis(static_cast<size_t>(n));
    for (auto& c : soumis) std::cin >> c.nom >> c.p >> c.t >> c.x0 >> c.x1 >> c.z >> c.couleur;

    std::vector<Commande> trie = soumis;
    std::stable_sort(trie.begin(), trie.end(), [](const Commande& a, const Commande& b) {
        if (a.p != b.p) return a.p < b.p;
        return a.t < b.t;
    });

    std::cout << "ORDRE";
    for (const auto& c : trie) std::cout << ' ' << c.nom;
    std::cout << '\n';
    std::cout << "SOUMIS EMISES " << compterLiaisons(soumis) << '\n';
    std::cout << "TRIE EMISES " << compterLiaisons(trie) << '\n';

    std::vector<Pixel> a = dessiner(soumis, w, test);
    std::vector<Pixel> b = dessiner(trie, w, test);
    long long diff = 0;
    for (size_t i = 0; i < a.size(); i++) {
        if (a[i].couleur != b[i].couleur || a[i].profondeur != b[i].profondeur) diff++;
    }
    std::cout << "IMAGE IDENTIQUE " << (diff == 0 ? "OUI" : "NON") << '\n';
    std::cout << "PIXELS DIFFERENTS " << diff << '\n';
    return 0;
}
