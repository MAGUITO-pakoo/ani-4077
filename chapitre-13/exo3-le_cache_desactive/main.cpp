#include <iostream>

int main() {
    long long n = 0;
    std::cin >> n;

    long long dernier[3] = {0, 0, 0};  // programme, texture, tableau
    long long emis[3] = {0, 0, 0};
    long long emisSansCache = 0;

    for (long long i = 0; i < n; i++) {
        long long id[3] = {0, 0, 0};
        std::cin >> id[0] >> id[1] >> id[2];
        for (int c = 0; c < 3; c++) {
            if (id[c] != dernier[c]) {
                emis[c]++;
                dernier[c] = id[c];
            }
            emisSansCache++;
        }
    }

    const long long ancien = 4 * n;
    const long long demandees = 1 + 3 * n;
    const long long emisAvec = emis[0] + emis[1] + emis[2];
    // La liaison de cible (0) n'est jamais émise : le cache de cible vaut déjà 0.
    const long long evitees = demandees - emisAvec;
    const long long evSans = demandees - emisSansCache;

    std::cout << "ANCIEN " << ancien << '\n';
    std::cout << "DEMANDEES " << demandees << '\n';
    std::cout << "AVEC CACHE " << emisAvec << " EVITEES " << evitees << '\n';
    std::cout << "SANS CACHE " << emisSansCache << " EVITEES " << evSans << '\n';
    std::cout << "EMIS PROGRAMME " << emis[0] << " TEXTURE " << emis[1]
              << " TABLEAU " << emis[2] << " CIBLE 0\n";
    std::cout << "ECART TOTAL " << (ancien - emisAvec) << " DELIAGE " << (ancien - demandees)
              << " CACHE " << evitees << '\n';
    return 0;
}
