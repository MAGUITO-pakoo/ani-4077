#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>

int main() {
    double L, H;
    std::string type;
    std::cin >> L >> H >> type;

    double M[4][4] = {};
    if (type == "DIAG") {
        double k;
        std::cin >> k;
        for (int i = 0; i < 4; i++) M[i][i] = k;
    } else if (type == "PLEIN") {
        double k;
        std::cin >> k;
        for (auto& ligne : M)
            for (double& v : ligne) v = k;
    } else if (type == "ECHELLE") {
        double s;
        std::cin >> s;
        M[0][0] = M[1][1] = M[2][2] = s;
        M[3][3] = 1.0;
    }
    // VIDE : la matrice construite sans argument vaut zéro partout.

    int t = 0;
    std::cin >> t;
    int visibles = 0;

    for (int n = 1; n <= t; n++) {
        double s[3][3];
        for (auto& v : s)
            for (double& c : v) std::cin >> c;

        double X[3], Y[3];
        bool rien = false;
        for (int i = 0; i < 3; i++) {
            double sommet[4] = {s[i][0], s[i][1], s[i][2], 1.0};
            double p[4];
            for (int r = 0; r < 4; r++) {
                p[r] = 0.0;
                for (int c = 0; c < 4; c++) p[r] += M[r][c] * sommet[c];
            }
            // Le programme ne découpe pas : un sommet avec pw <= 0 suffit pour tout rejeter.
            if (p[3] <= 0.0) {
                rien = true;
                break;
            }
            X[i] = (p[0] / p[3] + 1.0) / 2.0 * L;
            Y[i] = (p[1] / p[3] + 1.0) / 2.0 * H;
        }

        if (rien) {
            std::printf("TRIANGLE %d RIEN\n", n);
            continue;
        }
        double aire = std::fabs((X[1] - X[0]) * (Y[2] - Y[0]) - (X[2] - X[0]) * (Y[1] - Y[0])) / 2.0;
        char tampon[64];
        std::snprintf(tampon, sizeof(tampon), "%.1f", aire);
        if (std::string(tampon) == "0.0") {
            std::printf("TRIANGLE %d DEGENERE\n", n);
        } else {
            std::printf("TRIANGLE %d AIRE %s\n", n, tampon);
            visibles++;
        }
    }
    std::printf("VISIBLES %d SUR %d\n", visibles, t);
    return 0;
}
