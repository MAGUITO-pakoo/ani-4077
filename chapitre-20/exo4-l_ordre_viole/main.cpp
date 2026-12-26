#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Mat {
    double m[3][3];
};

static Mat produit(const Mat& a, const Mat& b) {
    Mat r{};
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            double s = 0.0;
            for (int k = 0; k < 3; k++) {
                s += a.m[i][k] * b.m[k][j];
            }
            r.m[i][j] = s;
        }
    }
    return r;
}

static void ecrire(double v) {
    // Moins de 0.0005 en valeur absolue : 0.000, jamais -0.000.
    if (std::fabs(v) < 0.0005) {
        v = 0.0;
    }
    std::printf("%.3f", v);
}

struct Propose {
    int parent;
    double x, z, angle;
};

int main() {
    std::string mode;
    int n = 0;
    std::cin >> mode >> n;
    bool verifie = (mode == "VERIFIE");

    std::vector<Propose> acceptes;
    int refuses = 0;

    for (int k = 1; k <= n; k++) {
        Propose p{};
        std::cin >> p.parent >> p.x >> p.z >> p.angle;
        // Un parent qui n'existe pas encore est refusé ; le refusé ne prend pas d'index.
        if (verifie && p.parent >= static_cast<int>(acceptes.size())) {
            std::printf("REFUSE %d PARENT %d\n", k, p.parent);
            refuses++;
            continue;
        }
        acceptes.push_back(p);
    }

    const double pi = std::acos(-1.0);
    size_t total = acceptes.size();
    std::vector<Mat> monde(total, Mat{}); // matrices nulles au départ

    // Une seule boucle, de l'index 0 au dernier, sans récursion.
    for (size_t i = 0; i < total; i++) {
        double a = acceptes[i].angle * pi / 180.0;
        double c = std::cos(a), s = std::sin(a);
        Mat locale{};
        locale.m[0][0] = c;
        locale.m[0][1] = s;
        locale.m[0][2] = acceptes[i].x;
        locale.m[1][0] = -s;
        locale.m[1][1] = c;
        locale.m[1][2] = acceptes[i].z;
        locale.m[2][2] = 1.0;

        if (acceptes[i].parent < 0) {
            monde[i] = locale;
        } else {
            monde[i] = produit(monde[static_cast<size_t>(acceptes[i].parent)], locale);
        }
    }

    for (size_t i = 0; i < total; i++) {
        if (monde[i].m[2][2] == 0.0) {
            std::printf("%zu NUL\n", i);
        } else {
            std::printf("%zu ", i);
            ecrire(monde[i].m[0][2]);
            std::printf(" ");
            ecrire(monde[i].m[1][2]);
            std::printf("\n");
        }
    }
    std::printf("ACCEPTES %zu REFUSES %d\n", total, refuses);
    return 0;
}
