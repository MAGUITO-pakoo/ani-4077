#include <cmath>
#include <iostream>
#include <set>
#include <vector>

int main() {
    int n = 0;
    std::cin >> n;
    std::vector<std::vector<double>> carte(static_cast<size_t>(n),
                                           std::vector<double>(static_cast<size_t>(n)));
    for (auto& rangee : carte) {
        for (auto& v : rangee) {
            std::cin >> v;
        }
    }

    double biais = 0;
    int nf = 0;
    std::cin >> biais >> nf;

    auto borner = [&](long long i) {
        if (i < 0) return 0LL;
        if (i > n - 1) return static_cast<long long>(n - 1);
        return i;
    };

    std::set<int> niveaux;

    for (int k = 0; k < nf; k++) {
        double x, y, z;
        std::cin >> x >> y >> z;

        if (z > 1000 || x < 0 || x > 1 || y < 0 || y > 1) {
            std::cout << k << " HORS\n";
            continue;
        }

        long long col = borner(static_cast<long long>(std::floor(x * n)));
        long long rang = borner(static_cast<long long>(std::floor(y * n)));

        // On compare z - biais à la carte, strictement.
        auto dansOmbre = [&](long long cc, long long rr) {
            return (z - biais) > carte[static_cast<size_t>(rr)][static_cast<size_t>(cc)];
        };

        int seul = dansOmbre(col, rang) ? 1 : 0;
        int q = 0;
        for (int dr = -1; dr <= 1; dr++) {
            for (int dc = -1; dc <= 1; dc++) {
                if (dansOmbre(borner(col + dc), borner(rang + dr))) {
                    q++;
                }
            }
        }
        if (q > 0 && q < 9) {
            niveaux.insert(q);
        }
        std::cout << k << " SEUL " << seul << " FILTRE " << q << "/9\n";
    }

    std::cout << "INTERMEDIAIRES " << niveaux.size() << '\n';
    return 0;
}
