#include <iostream>
#include <string>
#include <vector>

int main() {
    int p = 0;
    std::cin >> p;
    long long totalAcceptes = 0, totalRefuses = 0;

    for (int i = 0; i < p; i++) {
        std::string mot, nom;
        long long maxi = 0, d = 0;
        std::cin >> mot >> nom >> maxi >> d;

        long long acceptes = 0;
        std::vector<std::string> refuses;
        for (long long j = 0; j < d; j++) {
            std::string objet;
            long long prog = 0, tex = 0;
            std::cin >> objet >> prog >> tex;
            // Un plafond de 0 signifie : pas de plafond.
            if (maxi == 0 || acceptes < maxi) acceptes++;
            else refuses.push_back(objet);
        }

        std::cout << nom << " ACCEPTES " << acceptes << " REFUSES " << refuses.size() << '\n';
        if (!refuses.empty()) {
            std::cout << "REFUS " << nom;
            for (const auto& o : refuses) std::cout << ' ' << o;
            std::cout << '\n';
        }
        totalAcceptes += acceptes;
        totalRefuses += static_cast<long long>(refuses.size());
    }
    std::cout << "TOTAL ACCEPTES " << totalAcceptes << " REFUSES " << totalRefuses << '\n';
    return 0;
}
