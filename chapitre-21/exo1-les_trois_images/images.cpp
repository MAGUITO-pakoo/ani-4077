#include <cmath>
#include <iostream>

static int versOctet(double c) {
    return static_cast<int>(std::floor(c * 255.0 + 0.5));
}

int main() {
    double L, H, e, g, k;
    int n = 0;
    std::cin >> L >> H >> e >> g >> k >> n;

    if (n == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    for (int i = 0; i < n; i++) {
        double x, y;
        int octets[3];
        std::cin >> x >> y >> octets[0] >> octets[1] >> octets[2];

        // La vignette est la même pour les trois canaux.
        double du = (x + 0.5) / L - 0.5;
        double dv = (y + 0.5) / H - 0.5;
        double f = 1.0 - k * (du * du + dv * dv) * 4.0;
        if (f < 0.0) f = 0.0;
        if (f > 1.0) f = 1.0;

        int sans[3], avec[3];
        for (int c = 0; c < 3; c++) {
            // Exposition, puis Reinhard.
            double v = octets[c] / 255.0 * e;
            v = v / (1.0 + v);
            // SANS saute la conversion : c'est un gamma de 1.
            sans[c] = versOctet(v * f);
            // AVEC élève à la puissance 1 / g, puis la vignette s'applique après.
            avec[c] = versOctet(std::pow(v, 1.0 / g) * f);
        }

        std::cout << "PIXEL " << static_cast<long long>(x) << ' ' << static_cast<long long>(y)
                  << " BRUT " << octets[0] << ' ' << octets[1] << ' ' << octets[2] << " SANS "
                  << sans[0] << ' ' << sans[1] << ' ' << sans[2] << " AVEC " << avec[0] << ' '
                  << avec[1] << ' ' << avec[2] << '\n';
    }
    return 0;
}
