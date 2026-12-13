#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <vector>

struct Point {
    double x, y, z;
};

// Rotation autour de Y. L'angle est en radians.
static Point tourner(const Point& p, double a) {
    double c = std::cos(a);
    double s = std::sin(a);
    return {p.x * c + p.z * s, p.y, -p.x * s + p.z * c};
}

struct Largeurs {
    double lx, lz;
};

static Largeurs largeurs(const std::vector<Point>& points) {
    double minX = points[0].x, maxX = points[0].x;
    double minZ = points[0].z, maxZ = points[0].z;
    for (const auto& p : points) {
        minX = std::min(minX, p.x);
        maxX = std::max(maxX, p.x);
        minZ = std::min(minZ, p.z);
        maxZ = std::max(maxZ, p.z);
    }
    return {maxX - minX, maxZ - minZ};
}

int main() {
    int n = 0;
    std::cin >> n;

    std::vector<Point> points(static_cast<size_t>(n));
    for (auto& p : points) {
        std::cin >> p.x >> p.y >> p.z;
    }

    double taille = 0.0;
    int nombreAngles = 0;
    std::cin >> taille >> nombreAngles;

    std::vector<long long> angles(static_cast<size_t>(nombreAngles));
    for (auto& a : angles) {
        std::cin >> a;
    }

    // La boîte englobante, calculée une seule fois.
    Point mini = points[0];
    Point maxi = points[0];
    for (const auto& p : points) {
        mini = {std::min(mini.x, p.x), std::min(mini.y, p.y), std::min(mini.z, p.z)};
        maxi = {std::max(maxi.x, p.x), std::max(maxi.y, p.y), std::max(maxi.z, p.z)};
    }
    Point centre = {(mini.x + maxi.x) / 2.0, (mini.y + maxi.y) / 2.0, (mini.z + maxi.z) / 2.0};

    double plusGrand = std::max({maxi.x - mini.x, maxi.y - mini.y, maxi.z - mini.z});
    double diviseur = (plusGrand == 0.0) ? 1.0 : plusGrand;
    double echelle = taille / diviseur;

    std::printf("MIN %.3f %.3f %.3f\n", mini.x, mini.y, mini.z);
    std::printf("MAX %.3f %.3f %.3f\n", maxi.x, maxi.y, maxi.z);
    std::printf("CENTRE %.3f %.3f %.3f\n", centre.x, centre.y, centre.z);
    std::printf("PLUS GRAND COTE %.3f\n", plusGrand);
    std::printf("ECHELLE %.3f\n", echelle);

    // Les huit coins de la boîte de départ.
    std::vector<Point> coins;
    for (int i = 0; i < 8; i++) {
        coins.push_back({(i & 1) ? maxi.x : mini.x, (i & 2) ? maxi.y : mini.y,
                         (i & 4) ? maxi.z : mini.z});
    }

    const double pi = std::acos(-1.0);

    for (long long degres : angles) {
        double a = static_cast<double>(degres) * pi / 180.0;

        // La boîte serrée : celle des N points tournés.
        std::vector<Point> tournes;
        for (const auto& p : points) {
            tournes.push_back(tourner(p, a));
        }
        Largeurs serree = largeurs(tournes);

        // La boîte tournée : celle des 8 coins de la boîte de départ, tournés.
        std::vector<Point> coinsTournes;
        for (const auto& c : coins) {
            coinsTournes.push_back(tourner(c, a));
        }
        Largeurs boite = largeurs(coinsTournes);

        double surfaceSerree = serree.lx * serree.lz;
        double surfaceBoite = boite.lx * boite.lz;
        long long pourcent = 100;
        if (surfaceSerree != 0.0) {
            pourcent = static_cast<long long>(std::floor(surfaceBoite / surfaceSerree * 100.0 + 0.5));
        }

        std::printf("ANGLE %lld SERREE %.3f %.3f BOITE %.3f %.3f SURFACE %lld\n", degres, serree.lx,
                    serree.lz, boite.lx, boite.lz, pourcent);
    }
    return 0;
}
