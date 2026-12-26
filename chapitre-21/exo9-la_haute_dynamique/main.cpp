#include <cmath>
#include <iostream>
#include <numeric>
#include <set>
#include <string>
#include <vector>

// Le demi-flottant le plus proche, à égalité celui dont le dernier pas est pair.
static double versDemi(double v) {
    if (v <= 0.0) return 0.0;
    double pas;
    if (v < std::ldexp(1.0, -14)) {
        pas = std::ldexp(1.0, -24);
    } else {
        int e;
        std::frexp(v, &e); // v = m * 2^e avec m dans [0.5, 1)
        pas = std::ldexp(1.0, (e - 1) - 10);
    }
    return std::nearbyint(v / pas) * pas; // arrondi à l'entier pair le plus proche
}

static int afficher(double c, double e, double g) {
    c = c * e;
    c = c / (1.0 + c);
    c = std::pow(c, 1.0 / g);
    return static_cast<int>(std::floor(c * 255.0 + 0.5));
}

int main() {
    long long L, H, P;
    double e, g;
    int n = 0;
    std::cin >> L >> H >> P >> e >> g >> n;
    std::vector<std::string> textes(static_cast<size_t>(n));
    for (auto& t : textes) std::cin >> t;

    long long a = L * H * (4 + P);
    long long b = L * H * (8 + P);
    long long d = std::gcd(b, a);
    if (d == 0) d = 1;

    std::cout << "CIBLE RGBA8 " << a << " RGBA16F " << b << " RAPPORT " << b / d;
    if (a / d != 1) {
        std::cout << '/' << a / d;
    }
    std::cout << '\n';

    if (n == 0) {
        std::cout << "VALEURS AUCUNE\n";
        return 0;
    }

    std::set<int> huit, seize;
    for (const std::string& t : textes) {
        double v = std::stod(t);
        // RGBA8 : coupé entre 0 et 1, rangé sur un octet, relu en divisant par 255.
        double borne = v < 0.0 ? 0.0 : (v > 1.0 ? 1.0 : v);
        double c8 = std::floor(borne * 255.0 + 0.5) / 255.0;
        double c16 = versDemi(v);
        int s8 = afficher(c8, e, g);
        int s16 = afficher(c16, e, g);
        huit.insert(s8);
        seize.insert(s16);
        std::cout << t << " HUIT " << s8 << " SEIZE " << s16 << '\n';
    }
    std::cout << "DISTINCTS HUIT " << huit.size() << " SEIZE " << seize.size() << '\n';
    return 0;
}
