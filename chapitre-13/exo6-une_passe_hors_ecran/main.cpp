#include <iostream>
#include <map>
#include <string>

struct Cible {
    int numero = 0;
    long long l = 0;
    long long h = 0;
};

int main() {
    int c = 0;
    std::cin >> c;
    std::map<std::string, Cible> cibles;
    for (int i = 1; i <= c; i++) {
        std::string nom;
        Cible t;
        std::cin >> nom >> t.l >> t.h;
        t.numero = i;
        cibles[nom] = t;
    }

    int p = 0;
    std::cin >> p;

    long long cCible = 0, cProg = 0, cTex = 0, cTab = 0;
    long long dessins = 0, demandees = 0, emises = 0;

    for (int k = 1; k <= p; k++) {
        std::string mot, dest;
        long long l = 0, h = 0, ec = 0, ep = 0, d = 0;
        std::cin >> mot >> dest >> l >> h >> ec >> ep >> d;

        bool fenetre = (dest == "FENETRE");
        auto it = cibles.find(dest);
        bool valide = fenetre || it != cibles.end();

        if (!valide) {
            std::cout << "PASSE " << k << ' ' << dest << " IGNOREE\n";
            for (long long i = 0; i < d; i++) {
                long long pp, tt;
                std::cin >> pp >> tt;
            }
            continue;
        }

        long long w = l, hh = h;
        long long numero = 0;
        if (!fenetre) {
            w = it->second.l;
            hh = it->second.h;
            numero = it->second.numero;
        }
        std::cout << "PASSE " << k << ' ' << dest << " VIEWPORT " << w << ' ' << hh << " EFFACE";
        if (ec == 1) std::cout << " COULEUR";
        if (ep == 1) std::cout << " PROFONDEUR";
        if (ec == 0 && ep == 0) std::cout << " RIEN";
        std::cout << '\n';

        demandees++;
        if (fenetre) {
            if (cCible != 0) { emises++; cCible = 0; }
        } else {
            emises++;
            cCible = numero;
        }

        for (long long i = 0; i < d; i++) {
            long long pp = 0, tt = 0;
            std::cin >> pp >> tt;
            dessins++;
            demandees += 3;
            if (pp != cProg) { emises++; cProg = pp; }
            if (tt != cTex) { emises++; cTex = tt; }
            if (1 != cTab) { emises++; cTab = 1; }
        }
    }
    std::cout << "DESSINS " << dessins << '\n';
    std::cout << "DEMANDEES " << demandees << '\n';
    std::cout << "EMISES " << emises << '\n';
    return 0;
}
