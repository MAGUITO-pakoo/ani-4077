#include <algorithm>
#include <cmath>
#include <iostream>

static int versOctet(double c, double g) {
    return static_cast<int>(std::floor(std::pow(c, 1.0 / g) * 255.0 + 0.5));
}

static int saturation(int a, int b, int c) {
    int grand = std::max({a, b, c});
    int petit = std::min({a, b, c});
    if (grand == 0) return 0;
    return 100 * (grand - petit) / grand;
}

int main() {
    double e = 0, g = 0;
    int n = 0;
    std::cin >> e >> g >> n;
    if (n == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    int acesPlus = 0;
    for (int k = 1; k <= n; k++) {
        double canal[3];
        std::cin >> canal[0] >> canal[1] >> canal[2];
        int rei[3], aces[3];
        for (int i = 0; i < 3; i++) {
            double v = canal[i];
            if (v < 0.0) v = 0.0;
            double x = v * e; // l'exposition passe avant les deux courbes
            double r = x / (1.0 + x);
            double a = x * (2.51 * x + 0.03) / (x * (2.43 * x + 0.59) + 0.14);
            if (a > 1.0) a = 1.0;
            rei[i] = versOctet(r, g);
            aces[i] = versOctet(a, g);
        }
        int sr = saturation(rei[0], rei[1], rei[2]);
        int sa = saturation(aces[0], aces[1], aces[2]);
        const char* plus = (sr > sa) ? "REINHARD" : (sa > sr ? "ACES" : "EGAL");
        if (sa > sr) acesPlus++;
        std::cout << "COULEUR " << k << " REINHARD " << rei[0] << ' ' << rei[1] << ' ' << rei[2]
                  << " SAT " << sr << " ACES " << aces[0] << ' ' << aces[1] << ' ' << aces[2]
                  << " SAT " << sa << " PLUS SATURE " << plus << '\n';
    }
    std::cout << "ACES PLUS SATURE " << acesPlus << " SUR " << n << '\n';
    return 0;
}
