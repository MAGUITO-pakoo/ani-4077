#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Objet {
    std::string nom;
    int espace = 0;
    long long nuanceur = 0, texture = 0;
};

static void trier(std::vector<Objet>& v) {
    std::stable_sort(v.begin(), v.end(), [](const Objet& a, const Objet& b) {
        if (a.espace != b.espace) return a.espace < b.espace;
        if (a.nuanceur != b.nuanceur) return a.nuanceur < b.nuanceur;
        return a.texture < b.texture;
    });
}

struct Cache {
    long long p = 0, t = 0, m = 0;
    long long emises = 0;
    void lier(const Objet& o) {
        if (o.nuanceur != p) { emises++; p = o.nuanceur; }
        if (o.texture != t) { emises++; t = o.texture; }
        if (1 != m) { emises++; m = 1; }
    }
};

int main() {
    int k = 0;
    std::cin >> k;
    std::vector<Objet> file, tous;
    Cache cache;
    int vidage = 0;
    long long monde = 0;
    bool vuInterface = false;

    for (int i = 0; i < k; i++) {
        std::string appel;
        std::cin >> appel;
        if (appel == "SOUMETTRE") {
            Objet o;
            std::string esp;
            std::cin >> o.nom >> esp >> o.nuanceur >> o.texture;
            o.espace = (esp == "INTERFACE") ? 1 : 0;
            file.push_back(o);
            tous.push_back(o);
        } else if (appel == "VIDER") {
            vidage++;
            trier(file);
            std::cout << "VIDAGE " << vidage;
            if (file.empty()) std::cout << " AUCUN";
            for (const Objet& o : file) {
                std::cout << ' ' << o.nom;
                cache.lier(o);
                if (o.espace == 1) vuInterface = true;
                else if (vuInterface) monde++;
            }
            std::cout << '\n';
            file.clear();
        }
    }

    // Un seul vidage : tous les objets soumis, triés, avec un cache neuf.
    std::vector<Objet> unique = tous;
    trier(unique);
    Cache neuf;
    for (const Objet& o : unique) neuf.lier(o);

    std::cout << "EMISES " << cache.emises << '\n';
    std::cout << "UN SEUL VIDAGE EMISES " << neuf.emises << '\n';
    std::cout << "OUBLIES " << file.size() << '\n';
    std::cout << "INTERFACE AVANT MONDE " << monde << '\n';
    return 0;
}
