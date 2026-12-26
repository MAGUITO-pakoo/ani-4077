#include <cmath>
#include <iostream>
#include <set>
#include <string>
#include <vector>

int main() {
    double e = 0, g = 0;
    int n = 0;
    std::cin >> e >> g >> n;
    std::vector<std::string> textes(static_cast<size_t>(n));
    for (auto& t : textes) {
        std::cin >> t;
    }
    if (n == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    auto versOctet = [&](double c) {
        return static_cast<int>(std::floor(std::pow(c, 1.0 / g) * 255.0 + 0.5));
    };

    std::set<int> niveauxCoupe, niveauxReinhard;
    int blancsCoupe = 0, blancsReinhard = 0;

    for (const std::string& t : textes) {
        double v = std::stod(t);
        if (v < 0.0) v = 0.0;
        double c = v * e; // l'exposition passe avant les deux méthodes

        double coupe = (c > 1.0) ? 1.0 : c;
        double reinhard = c / (1.0 + c);

        int a = versOctet(coupe);
        int b = versOctet(reinhard);
        niveauxCoupe.insert(a);
        niveauxReinhard.insert(b);
        if (a == 255) blancsCoupe++;
        if (b == 255) blancsReinhard++;
        std::cout << t << " COUPE " << a << " REINHARD " << b << '\n';
    }

    std::cout << "NIVEAUX COUPE " << niveauxCoupe.size() << " REINHARD " << niveauxReinhard.size()
              << '\n';
    std::cout << "BLANCS COUPE " << blancsCoupe << " REINHARD " << blancsReinhard << '\n';
    return 0;
}
