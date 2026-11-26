#include <iostream>
#include <string>
#include <vector>

struct Camera {
    long long cx = 0, cy = 0, z = 1;
};

struct Objet {
    std::string nature, nom;
    long long x = 0, y = 0, ex = 0, ey = 0;
};

static Objet appliquer(const Objet& o, const Camera& c) {
    Objet r = o;
    r.x = (o.x - c.cx) * c.z;
    r.y = (o.y - c.cy) * c.z;
    r.ex = o.ex * c.z;
    r.ey = o.ey * c.z;
    return r;
}

static bool visible(const Objet& o, long long l) {
    return o.x - o.ex <= l && o.x + o.ex >= -l && o.y - o.ey <= l && o.y + o.ey >= -l;
}

static void afficherPasse(const char* titre, const std::vector<Objet>& objets) {
    std::cout << "PASSE " << titre << '\n';
    if (objets.empty()) {
        std::cout << "AUCUN\n";
        return;
    }
    for (const Objet& o : objets) {
        std::cout << o.nom << ' ' << o.x << ' ' << o.y << ' ' << o.ex << ' ' << o.ey << '\n';
    }
}

int main() {
    long long l = 0;
    Camera principale, medaillon;
    int n = 0;
    std::cin >> l >> principale.cx >> principale.cy >> principale.z
             >> medaillon.cx >> medaillon.cy >> medaillon.z >> n;
    std::vector<Objet> objets(static_cast<size_t>(n));
    for (auto& o : objets) std::cin >> o.nature >> o.nom >> o.x >> o.y >> o.ex >> o.ey;

    std::vector<Objet> envoyesPrincipale, envoyesMedaillon;
    long long ecartees = 0, calculs = 0;

    for (const Objet& o : objets) {
        Objet finale = o;
        if (o.nature == "MONDE") {
            finale = appliquer(o, principale);
            calculs++;
        }
        if (visible(finale, l)) envoyesPrincipale.push_back(finale);
        else ecartees++;
    }
    for (const Objet& o : objets) {
        if (o.nature != "MONDE") continue;
        Objet finale = appliquer(o, medaillon);
        calculs++;
        if (visible(finale, l)) envoyesMedaillon.push_back(finale);
        else ecartees++;
    }

    afficherPasse("PRINCIPALE", envoyesPrincipale);
    afficherPasse("MEDAILLON", envoyesMedaillon);
    std::cout << "COMMANDES " << envoyesPrincipale.size() + envoyesMedaillon.size() << '\n';
    std::cout << "ECARTEES " << ecartees << '\n';
    std::cout << "CALCULS " << calculs << '\n';
    return 0;
}
