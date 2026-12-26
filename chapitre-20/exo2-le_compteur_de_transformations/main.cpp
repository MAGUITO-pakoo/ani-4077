#include <iostream>
#include <vector>

int main() {
    int n = 0;
    std::cin >> n;
    std::vector<int> parent(static_cast<size_t>(n));
    for (auto& p : parent) {
        std::cin >> p;
    }

    int frames = 0;
    std::cin >> frames;

    // Au départ, tous les nœuds sont sales.
    std::vector<bool> sale(static_cast<size_t>(n), true);
    long long total = 0;

    for (int f = 1; f <= frames; f++) {
        int k = 0;
        std::cin >> k;
        long long examines = 0;

        for (int m = 0; m < k; m++) {
            int i = 0;
            std::cin >> i;
            sale[static_cast<size_t>(i)] = true;
            // Le balayage va vers l'avant : un parent a toujours un index plus petit.
            for (int j = i + 1; j < n; j++) {
                examines++;
                int p = parent[static_cast<size_t>(j)];
                if (p >= 0 && sale[static_cast<size_t>(p)]) {
                    sale[static_cast<size_t>(j)] = true;
                }
            }
        }

        // Une seule boucle de propagation : chaque nœud sale est recalculé puis nettoyé.
        long long recalcules = 0;
        for (int j = 0; j < n; j++) {
            if (sale[static_cast<size_t>(j)]) {
                recalcules++;
                sale[static_cast<size_t>(j)] = false;
            }
        }
        total += recalcules;
        std::cout << "IMAGE " << f << " RECALCULES " << recalcules << " EXAMINES " << examines
                  << '\n';
    }

    std::cout << "TOTAL " << total << " SANS-DRAPEAU " << static_cast<long long>(n) * frames
              << '\n';
    return 0;
}
