#include <cctype>
#include <iostream>
#include <map>
#include <string>

static long long carres(const std::string& ligne, const std::map<char, unsigned long long>& glyphes) {
    long long total = 0;
    for (char ch : ligne) {
        // Une minuscule se dessine avec sa majuscule.
        char c = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        auto it = glyphes.find(c);
        if (it != glyphes.end()) {
            // Un glyphe tient sur 35 bits : 64 bits obligatoires.
            total += __builtin_popcountll(it->second);
        }
    }
    return total;
}

static void ecrirePart(long long texte, long long dessins) {
    if (dessins == 0) {
        std::cout << "PART AUCUNE";
    } else {
        std::cout << "PART " << texte * 100 / dessins;
    }
}

int main() {
    int g = 0;
    std::cin >> g;
    std::map<char, unsigned long long> glyphes;
    for (int i = 0; i < g; i++) {
        std::string c, m;
        std::cin >> c >> m;
        glyphes[c[0]] = std::stoull(m, nullptr, 16);
    }

    long long v = 0;
    int l = 0;
    std::cin >> v >> l;
    std::string reste;
    std::getline(std::cin, reste); // fin de la ligne précédente

    std::map<int, long long> parLigne;
    long long texte = 0;
    for (int k = 1; k <= l; k++) {
        std::string ligne;
        std::getline(std::cin, ligne);
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
        long long n = carres(ligne, glyphes);
        parLigne[k] = n;
        texte += n;
        std::cout << "LIGNE " << k << " CARRES " << n << '\n';
    }

    long long dessins = v + texte;
    std::cout << "TEXTE " << texte << '\n';
    std::cout << "DESSINS " << dessins << '\n';
    ecrirePart(texte, dessins);
    std::cout << '\n';

    for (int k = 1; k <= l; k++) {
        long long t = texte - parLigne[k];
        long long d = v + t;
        std::cout << "SANS LIGNE " << k << " DESSINS " << d << ' ';
        ecrirePart(t, d);
        std::cout << '\n';
    }
    return 0;
}
