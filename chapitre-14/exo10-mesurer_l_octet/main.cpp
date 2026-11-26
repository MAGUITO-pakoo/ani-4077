#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Info {
    long long taille = 0;
    long long alignement = 1;
};

static long long arrondir(long long valeur, long long multiple) {
    return (valeur + multiple - 1) / multiple * multiple;
}

int main() {
    std::string mot;
    int bits = 64;
    std::cin >> mot >> bits;

    std::map<std::string, Info> types;
    types["bool"] = {1, 1};
    types["int"] = {4, 4};
    types["float"] = {4, 4};
    const long long p = (bits == 64) ? 8 : 4;
    types["pointeur"] = {p, p};

    int s = 0;
    std::cin >> s;
    std::map<std::string, Info> structures;
    for (int i = 0; i < s; i++) {
        std::string nom;
        int k = 0;
        std::cin >> mot >> nom >> k;
        long long fin = 0, somme = 0, align = 1;
        for (int j = 0; j < k; j++) {
            std::string type;
            long long nombre = 1;
            std::cin >> type >> nombre;
            const Info& t = types[type];
            fin = arrondir(fin, t.alignement);
            fin += nombre * t.taille;
            somme += nombre * t.taille;
            if (t.alignement > align) align = t.alignement;
        }
        Info info;
        info.alignement = align;
        info.taille = arrondir(fin, align);
        types[nom] = info;
        structures[nom] = info;
        std::cout << nom << " TAILLE " << info.taille << " ALIGNEMENT " << info.alignement
                  << " PERTE " << (info.taille - somme) << '\n';
    }

    int e = 0;
    std::cin >> e;
    for (int i = 0; i < e; i++) {
        std::string a, b;
        std::cin >> mot >> a >> b;
        std::cout << "ECART " << a << ' ' << b << ' ' << (types[a].taille - types[b].taille) << '\n';
    }
    return 0;
}
