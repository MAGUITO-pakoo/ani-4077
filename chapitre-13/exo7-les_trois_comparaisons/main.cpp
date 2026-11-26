#include <iostream>
#include <string>
#include <vector>

struct Fragment {
    int pixel;
    int z;
    int couleur;
};

struct Resultat {
    std::vector<int> couleurs;
    std::vector<int> profondeurs;
};

// mode : 0 sans test, 1 <, 2 <=, 3 >, 4 toujours, 5 jamais
static Resultat appliquer(int mode, int n, int z0, const std::vector<Fragment>& frags) {
    Resultat r;
    r.couleurs.assign(static_cast<size_t>(n), 0);
    r.profondeurs.assign(static_cast<size_t>(n), z0);
    for (const Fragment& f : frags) {
        size_t p = static_cast<size_t>(f.pixel);
        int s = r.profondeurs[p];
        if (mode == 0) {
            r.couleurs[p] = f.couleur;
            continue;
        }
        bool passe = false;
        switch (mode) {
            case 1: passe = f.z < s; break;
            case 2: passe = f.z <= s; break;
            case 3: passe = f.z > s; break;
            case 4: passe = true; break;
            default: passe = false; break;
        }
        if (passe) {
            r.couleurs[p] = f.couleur;
            r.profondeurs[p] = f.z;
        }
    }
    return r;
}

static void afficher(const char* nom, const Resultat& r) {
    std::cout << nom << " COULEURS";
    for (int c : r.couleurs) std::cout << ' ' << c;
    std::cout << " PROFONDEURS";
    for (int z : r.profondeurs) std::cout << ' ' << z;
    std::cout << '\n';
}

int main() {
    int n = 0, z0 = 0, f = 0;
    std::cin >> n >> z0 >> f;
    std::vector<Fragment> frags(static_cast<size_t>(f));
    for (auto& fr : frags) std::cin >> fr.pixel >> fr.z >> fr.couleur;

    const char* noms[6] = {"SANSTEST", "PLUSPROCHE", "PLUSPROCHEOUEGAL", "PLUSLOIN", "TOUJOURS", "JAMAIS"};
    std::vector<Resultat> res;
    for (int m = 0; m < 6; m++) {
        res.push_back(appliquer(m, n, z0, frags));
        afficher(noms[m], res.back());
    }

    std::string couleurs, tampons;
    for (int m = 1; m < 6; m++) {
        if (res[static_cast<size_t>(m)].couleurs == res[0].couleurs) {
            couleurs += std::string(" ") + noms[m];
            if (res[static_cast<size_t>(m)].profondeurs == res[0].profondeurs) {
                tampons += std::string(" ") + noms[m];
            }
        }
    }
    std::cout << "MEMES COULEURS" << (couleurs.empty() ? " AUCUNE" : couleurs) << '\n';
    std::cout << "MEMES TAMPONS" << (tampons.empty() ? " AUCUNE" : tampons) << '\n';
    return 0;
}
