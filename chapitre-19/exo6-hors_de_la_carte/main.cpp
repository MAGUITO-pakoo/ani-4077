#include <cmath>
#include <cstdio>
#include <iostream>

struct V {
    double x, y, z;
};

static V croix(const V& a, const V& b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

static double point(const V& a, const V& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

int main() {
    double dx, dy, dz, e, P;
    int n = 0;
    std::cin >> dx >> dy >> dz >> e >> P >> n;

    // Direction nulle : on la remplace par une lumière verticale.
    V D{dx, dy, dz};
    double longueur = std::sqrt(point(D, D));
    if (longueur <= 0.000001) {
        D = {0, -1, 0};
    } else {
        D = {D.x / longueur, D.y / longueur, D.z / longueur};
    }

    V O{-D.x * P / 2.0, -D.y * P / 2.0, -D.z * P / 2.0};

    // Lumière presque verticale : (0, 1, 0) serait parallèle à D.
    V H = (std::fabs(D.y) > 0.99) ? V{0, 0, 1} : V{0, 1, 0};
    V R = croix(D, H);
    double lr = std::sqrt(point(R, R));
    R = {R.x / lr, R.y / lr, R.z / lr};
    V U = croix(R, D);

    int dans = 0, hors = 0, coupe = 0;
    for (int k = 0; k < n; k++) {
        V Q;
        std::cin >> Q.x >> Q.y >> Q.z;
        V W{Q.x - O.x, Q.y - O.y, Q.z - O.z};
        double px = point(R, W) / e * 0.5 + 0.5;
        double py = point(U, W) / e * 0.5 + 0.5;
        double pz = (point(D, W) - 0.1) / (P - 0.1);

        const char* verdict;
        if (pz > 1 || px < 0 || px > 1 || py < 0 || py > 1) {
            verdict = "HORS";
            hors++;
        } else if (pz < 0) {
            verdict = "COUPE";
            coupe++;
        } else {
            verdict = "DANS";
            dans++;
        }
        std::printf("%d X %.4f Y %.4f Z %.4f %s\n", k, px, py, pz, verdict);
    }
    std::printf("DANS %d HORS %d COUPE %d\n", dans, hors, coupe);
    return 0;
}
