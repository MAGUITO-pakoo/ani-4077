#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

static double profondeur(double f, double n, double d) {
    return (f + n) / (f - n) - 2.0 * f * n / ((f - n) * d);
}

static std::string deuxDecimales(double v) {
    char tampon[64];
    std::snprintf(tampon, sizeof(tampon), "%.2f", v);
    std::string s(tampon);
    if (s[0] == '-') {
        bool nul = true;
        for (char c : s) {
            if (c >= '1' && c <= '9') {
                nul = false;
            }
        }
        if (nul) {
            s.erase(0, 1);
        }
    }
    return s;
}

int main() {
    double n = 0;
    int bits = 0;
    double d1 = 0, d2 = 0;
    int k = 0;
    std::cin >> n >> bits;
    std::cin >> d1 >> d2;
    std::cin >> k;

    // On garde le texte lu pour réécrire le plan tel qu'il est donné.
    std::vector<std::string> textes(static_cast<size_t>(k));
    for (auto& t : textes) {
        std::cin >> t;
    }

    const double deuxB = std::ldexp(1.0, bits);

    bool referencePrise = false;
    long long reference = 0;
    int nonCoupes = 0;

    for (const auto& texte : textes) {
        double f = std::stod(texte);

        if (d2 > f) {
            std::cout << "LOINTAIN " << texte << " COUPE\n";
            continue;
        }

        long long niveaux =
            std::llround((profondeur(f, n, d2) - profondeur(f, n, d1)) / 2.0 * deuxB);

        if (!referencePrise) {
            referencePrise = true;
            reference = niveaux;
        }
        nonCoupes++;

        double perte = 0.0;
        if (reference != 0) {
            perte = 100.0 * static_cast<double>(reference - niveaux) / static_cast<double>(reference);
        }
        std::cout << "LOINTAIN " << texte << " NIVEAUX " << niveaux << " PERTE "
                  << deuxDecimales(perte) << '\n';
    }

    if (nonCoupes == 0) {
        std::cout << "AUCUN\n";
    }
    return 0;
}
