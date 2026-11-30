#include <iostream>
#include <string>
#include <vector>

struct Objet {
    std::string nom;
    bool monde = true;
    long long x = 0, y = 0, l = 0, h = 0;
};

int main() {
    long long x0 = 0, y0 = 0, vx = 0, vy = 0, z = 100;
    std::cin >> x0 >> y0 >> vx >> vy >> z;
    int k = 0;
    std::cin >> k;
    std::vector<long long> instants(static_cast<size_t>(k));
    for (auto& t : instants) std::cin >> t;

    int n = 0;
    std::cin >> n;
    std::vector<Objet> objets(static_cast<size_t>(n));
    for (auto& o : objets) {
        std::string esp;
        std::cin >> o.nom >> esp >> o.x >> o.y >> o.l >> o.h;
        o.monde = (esp == "MONDE");
    }

    for (long long t : instants) {
        const long long cx = x0 + vx * t;
        const long long cy = y0 + vy * t;
        std::cout << "T " << t << '\n';
        int dessines = 0, evites = 0;
        for (const Objet& o : objets) {
            long long x = o.x, y = o.y, l = o.l, h = o.h;
            if (o.monde) {
                // Les divisions entières tronquent vers zéro, comme en C++.
                x = (o.x - cx) * z / 100;
                y = (o.y - cy) * z / 100;
                l = o.l * z / 100;
                h = o.h * z / 100;
            }
            bool visible = x + l > -1000 && x - l < 1000 && y + h > -1000 && y - h < 1000;
            std::cout << o.nom << ' ' << x << ' ' << y << ' ' << (visible ? "VISIBLE" : "HORS") << '\n';
            if (visible) dessines++;
            else evites++;
        }
        std::cout << "DESSINES " << dessines << " EVITES " << evites << '\n';
    }
    return 0;
}
