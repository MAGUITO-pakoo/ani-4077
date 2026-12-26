#include <cmath>
#include <cstdio>
#include <iostream>
#include <vector>

int main() {
    double e = 0, P = 0, b = 0;
    long long c = 0;
    int k = 0;
    std::cin >> e >> c >> P >> b >> k;

    const double pi = std::acos(-1.0);
    double w = 2.0 * e / static_cast<double>(c);

    int premiereConstant = -1, premierePente = -1;

    for (int i = 0; i < k; i++) {
        int a = 0;
        std::cin >> a;
        double rad = a * pi / 180.0; // tan et cos attendent des radians

        double besoin = (w / 2.0) * std::tan(rad) / (P - 0.1);
        double biaisConstant = b;
        double biaisPente = b * (0.35 + 1.65 * (1.0 - std::cos(rad)));

        // Strictement plus petit que le besoin : de l'acné.
        bool acneConstant = biaisConstant < besoin;
        bool acnePente = biaisPente < besoin;

        if (acneConstant && premiereConstant < 0) premiereConstant = a;
        if (acnePente && premierePente < 0) premierePente = a;

        std::printf("ANGLE %d BESOIN %.6f CONSTANT %s PENTE %s\n", a, besoin,
                    acneConstant ? "ACNE" : "OK", acnePente ? "ACNE" : "OK");
    }

    if (premiereConstant < 0) {
        std::printf("PREMIERE ACNE CONSTANT AUCUNE\n");
    } else {
        std::printf("PREMIERE ACNE CONSTANT %d\n", premiereConstant);
    }
    if (premierePente < 0) {
        std::printf("PREMIERE ACNE PENTE AUCUNE\n");
    } else {
        std::printf("PREMIERE ACNE PENTE %d\n", premierePente);
    }
    return 0;
}
