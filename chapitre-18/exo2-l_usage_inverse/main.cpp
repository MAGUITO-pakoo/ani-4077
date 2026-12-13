#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>

// Trois décimales, jamais de zéro négatif.
static std::string formater(double v) {
    char tampon[64];
    std::snprintf(tampon, sizeof(tampon), "%.3f", v);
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

// Un octet lu en donnée vaut c ; lu en couleur, la carte défait la courbe sRGB.
static double lire(int octet, bool couleur) {
    double c = octet / 255.0;
    if (!couleur) {
        return c;
    }
    if (c <= 0.04045) {
        return c / 12.92;
    }
    return std::pow((c + 0.055) / 1.055, 2.4);
}

int main() {
    int n = 0;
    std::cin >> n;

    int fautes = 0;
    int pire = 0;
    double plusGrand = 0.0;

    for (int k = 1; k <= n; k++) {
        std::string nature, declare;
        int octet = 0;
        std::cin >> nature >> declare >> octet;

        bool natureCouleur = (nature == "COULEUR");
        bool declareCouleur = (declare == "COULEUR");

        // L'octet est lu deux fois : selon sa nature, puis selon sa déclaration.
        double juste = lire(octet, natureCouleur);
        double lu = lire(octet, declareCouleur);
        double ecart = lu - juste;

        const char* etat = "BON";
        if (natureCouleur != declareCouleur) {
            fautes++;
            if (octet == 0 || octet == 255) {
                etat = "INVISIBLE";
            } else if (lu < juste) {
                etat = "PLUS-SOMBRE";
            } else {
                etat = "PLUS-CLAIR";
            }
            // La pire faute : le plus grand écart en valeur absolue, la première à égalité.
            if (std::fabs(ecart) > plusGrand) {
                plusGrand = std::fabs(ecart);
                pire = k;
            }
        }

        std::cout << k << " JUSTE " << formater(juste) << " LU " << formater(lu) << " ECART "
                  << formater(ecart) << ' ' << etat << '\n';

        // Seule une donnée a une composante de normale.
        if (!natureCouleur) {
            std::cout << k << " COMPOSANTE " << formater(2.0 * juste - 1.0) << ' '
                      << formater(2.0 * lu - 1.0) << '\n';
        }
    }

    std::cout << "FAUTES " << fautes << '\n';
    if (pire == 0) {
        std::cout << "PIRE AUCUN\n";
    } else {
        std::cout << "PIRE " << pire << '\n';
    }
    return 0;
}
