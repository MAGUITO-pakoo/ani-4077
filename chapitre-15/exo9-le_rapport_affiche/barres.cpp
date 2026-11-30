#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<long long> v(7, 0);
    for (auto& x : v) std::cin >> x;
    long long w = 0;
    std::cin >> w;

    long long m = *std::max_element(v.begin(), v.end());
    const char* noms[7] = {"SOUMIS", "DESSINES", "REFUSES", "DEMANDEES", "EMISES", "NUANCEUR", "TEXTURE"};

    std::cout << "ECHELLE " << m << '\n';
    for (size_t i = 0; i < 7; i++) {
        long long l = 0;
        if (m > 0) {
            l = v[i] * w / m;  // multiplier avant de diviser
            if (v[i] > 0 && l == 0) l = 1;  // une valeur non nulle ne disparaît jamais
        }
        std::cout << noms[i] << ' ' << l << '\n';
    }
    std::cout << "ALERTE " << (v[2] > 0 ? "OUI" : "NON") << '\n';
    return 0;
}
