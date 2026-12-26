#include <iostream>
#include <string>

int main() {
    long long dx, dy, dz;
    std::string mode;
    int n = 0;
    std::cin >> dx >> dy >> dz >> mode >> n;

    long long totalGardees = 0, sansOmbre = 0;

    for (int i = 0; i < n; i++) {
        std::string nom;
        int t = 0;
        std::cin >> nom >> t;
        long long avant = 0, arriere = 0, profil = 0, gardees = 0;

        for (int j = 0; j < t; j++) {
            long long p[9];
            for (auto& v : p) {
                std::cin >> v;
            }
            // Normale = (B - A) x (C - A), en entiers, sans arrondi.
            long long ux = p[3] - p[0], uy = p[4] - p[1], uz = p[5] - p[2];
            long long vx = p[6] - p[0], vy = p[7] - p[1], vz = p[8] - p[2];
            long long nx = uy * vz - uz * vy;
            long long ny = uz * vx - ux * vz;
            long long nz = ux * vy - uy * vx;

            // Le signe moins retourne d vers la lumière.
            long long s = -(nx * dx + ny * dy + nz * dz);

            if (s > 0) {
                avant++;
                if (mode != "AVANT") gardees++;
            } else if (s < 0) {
                arriere++;
                if (mode != "ARRIERE") gardees++;
            } else {
                profil++; // jamais gardée
            }
        }

        bool ombre = gardees > 0;
        if (!ombre) sansOmbre++;
        totalGardees += gardees;
        std::cout << nom << " AVANT " << avant << " ARRIERE " << arriere << " PROFIL " << profil
                  << " GARDEES " << gardees << " OMBRE " << (ombre ? "OUI" : "NON") << '\n';
    }

    std::cout << "TOTAL GARDEES " << totalGardees << " SANS OMBRE " << sansOmbre << '\n';
    return 0;
}
