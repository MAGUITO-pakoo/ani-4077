#include <iostream>
#include <vector>

int main() {
    int k = 0;
    std::cin >> k;

    for (int i = 0; i < k; i++) {
        long long d = 0;
        std::cin >> d;
        if (d < 1) {
            d = 1;
        }

        long long positions = (d + 1) * (d + 1);

        // Le triplet d'un coin x est (x, x, 1) : il suffit de retenir à quelle place du
        // tableau chaque x a été rangé. Une recherche linéaire trouve x après (place + 1)
        // comparaisons, ou parcourt toute la liste (taille) si x est nouveau.
        std::vector<long long> place(static_cast<size_t>(positions + 1), -1);
        long long taille = 0;
        long long comparaisons = 0;
        long long coins = 0;

        for (long long j = 0; j < d; j++) {
            for (long long c = 0; c < d; c++) {
                long long a = j * (d + 1) + c + 1;
                long long b = a + 1;
                long long bas = a + d + 1;
                long long e = bas + 1;

                // Six coins par case, dans cet ordre : a, c, e, a, e, b.
                const long long ordre[6] = {a, bas, e, a, e, b};
                for (long long x : ordre) {
                    coins++;
                    long long p = place[static_cast<size_t>(x)];
                    if (p >= 0) {
                        comparaisons += p + 1;
                    } else {
                        comparaisons += taille;
                        place[static_cast<size_t>(x)] = taille;
                        taille++;
                    }
                }
            }
        }

        std::cout << "PLAN " << d << " SOMMETS " << taille << " COINS " << coins << " LINEAIRE "
                  << comparaisons << " HACHAGE " << coins << " RAPPORT " << (comparaisons / coins)
                  << '\n';
    }
    return 0;
}
