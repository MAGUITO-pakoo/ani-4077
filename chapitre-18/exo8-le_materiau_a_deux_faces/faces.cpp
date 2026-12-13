#include <iostream>
#include <string>
#include <vector>

// Passes et bascules pour une suite de réglages (true = DEUX).
static void compter(const std::vector<bool>& reglages, long long& passes, long long& bascules) {
    passes = 0;
    bascules = 0;
    bool etat = false; // l'état part de UNE
    bool precedent = false;
    for (size_t i = 0; i < reglages.size(); i++) {
        if (i == 0 || reglages[i] != precedent) {
            passes++;
        }
        if (reglages[i] != etat) {
            bascules++;
            etat = reglages[i];
        }
        precedent = reglages[i];
    }
}

int main() {
    int n = 0;
    std::cin >> n;

    long long dessines = 0, elimines = 0, retournes = 0;
    std::vector<bool> donne;

    for (int k = 1; k <= n; k++) {
        std::string mat;
        long long x1, y1, x2, y2, x3, y3;
        std::cin >> mat >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
        bool deux = (mat == "DEUX");

        // Le signe de l'aire décide : face, plat ou dos.
        long long A = (x2 - x1) * (y3 - y1) - (x3 - x1) * (y2 - y1);
        if (A == 0) {
            std::cout << k << " NUL IGNORE\n";
            continue;
        }
        donne.push_back(deux);
        if (A > 0) {
            dessines++;
            std::cout << k << " FACE DESSINE\n";
        } else if (deux) {
            retournes++;
            std::cout << k << " DOS RETOURNE\n";
        } else {
            elimines++;
            std::cout << k << " DOS ELIMINE\n";
        }
    }

    std::cout << "DESSINES " << dessines << " ELIMINES " << elimines << " RETOURNES " << retournes
              << '\n';

    // Tri stable : les UNE d'abord, puis les DEUX, chacun dans son ordre.
    std::vector<bool> trie;
    for (bool d : donne) {
        if (!d) trie.push_back(d);
    }
    for (bool d : donne) {
        if (d) trie.push_back(d);
    }

    long long p, b;
    compter(donne, p, b);
    std::cout << "DONNE PASSES " << p << " BASCULES " << b << '\n';
    compter(trie, p, b);
    std::cout << "TRIE PASSES " << p << " BASCULES " << b << '\n';
    return 0;
}
