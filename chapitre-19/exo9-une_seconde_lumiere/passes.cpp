#include <iostream>
#include <string>
#include <vector>

struct Passe {
    std::string type;
    long long a = 0, b = 0;
};

// Rejoue le cache de la cible liée. couleur = false : la clé est le numéro de la cible.
static void rejouer(const std::vector<Passe>& passes, bool parCouleur) {
    long long cache = 0;
    long long liee = 0; // la fenêtre est liée au départ
    long long numero = 0;
    bool juste = true;

    std::cout << (parCouleur ? "CLE COULEUR" : "CLE CIBLE");
    for (const Passe& p : passes) {
        if (p.type == "ECRAN") {
            if (cache != 0) {
                liee = 0;
            }
            cache = 0;
            if (liee != 0) {
                juste = false;
            }
        } else {
            numero++;
            liee = numero; // une passe vers une cible la lie toujours
            if (parCouleur) {
                cache = (p.type == "OMBRE") ? 0 : 100 + numero;
            } else {
                cache = numero;
            }
        }
        std::cout << ' ' << liee;
    }
    std::cout << (juste ? " JUSTE" : " FAUX") << '\n';
}

int main() {
    long long m = 0, u = 0;
    int np = 0;
    std::cin >> m >> u >> np;

    std::vector<Passe> passes;
    long long dessinsOmbre = 0, total = 0, octets = 0;

    for (int i = 0; i < np; i++) {
        Passe p;
        std::cin >> p.type;
        if (p.type == "OMBRE") {
            std::cin >> p.a;
            dessinsOmbre += m;
            total += m;
            octets += p.a * p.a * 4;
        } else if (p.type == "COULEUR") {
            std::cin >> p.a >> p.b;
            total += m;
            octets += p.a * p.b * 6;
        } else {
            total += m + u;
        }
        passes.push_back(p);
    }

    if (np == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    std::cout << "PASSES " << np << '\n';
    std::cout << "DESSINS OMBRE " << dessinsOmbre << " TOTAL " << total << '\n';
    std::cout << "OCTETS " << octets << '\n';
    rejouer(passes, false);
    rejouer(passes, true);
    return 0;
}
