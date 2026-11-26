#include <iostream>
#include <string>
#include <vector>

struct Op {
    std::string type;
    int cat = 0;
    long long id = 0;
};

static void rejouer(const std::vector<Op>& journal, bool vide, const char* nom) {
    long long reel[2] = {0, 0};
    long long cache[2] = {0, 0};
    long long demande[2] = {0, 0};
    long long emises = 0, evitees = 0, faux = 0, premier = 0, dessin = 0;

    for (const Op& op : journal) {
        if (op.type == "IMAGE") {
            if (vide) cache[0] = cache[1] = 0;
        } else if (op.type == "LIE") {
            demande[op.cat] = op.id;
            if (cache[op.cat] == op.id) {
                evitees++;
            } else {
                emises++;
                reel[op.cat] = op.id;
                cache[op.cat] = op.id;
            }
        } else if (op.type == "DEHORS") {
            reel[op.cat] = op.id;
        } else if (op.type == "DESSINE") {
            dessin++;
            if (reel[0] != demande[0] || reel[1] != demande[1]) {
                faux++;
                if (premier == 0) premier = dessin;
            }
        }
    }
    std::cout << nom << " EMISES " << emises << " EVITEES " << evitees << " FAUX " << faux
              << " PREMIER ";
    if (faux == 0) std::cout << "AUCUN\n";
    else std::cout << premier << '\n';
}

int main() {
    int n = 0;
    std::cin >> n;
    std::vector<Op> journal;
    for (int i = 0; i < n; i++) {
        Op op;
        std::cin >> op.type;
        if (op.type == "LIE" || op.type == "DEHORS") {
            std::string c;
            std::cin >> c >> op.id;
            op.cat = (c == "PROGRAMME") ? 0 : 1;
        }
        journal.push_back(op);
    }
    rejouer(journal, true, "VIDE");
    rejouer(journal, false, "GARDE");
    return 0;
}
