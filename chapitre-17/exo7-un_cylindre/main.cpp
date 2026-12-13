#include <iostream>
#include <string>

int main() {
    int k = 0;
    std::cin >> k;

    if (k == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    for (int i = 0; i < k; i++) {
        long long m = 0;
        std::string mode;
        std::cin >> m >> mode;

        // On corrige avant de construire.
        if (m < 3) {
            m = 3;
        }

        const bool facettes = (mode == "FACETTES");

        long long sommets = 0;
        long long doubles = 0;
        long long triples = 0;

        // Les points : m sur le cercle du bas, m sur celui du haut, et les deux centres.
        long long positions = 2 * m + 2;

        if (facettes) {
            // Chaque face du côté a ses 4 sommets, et chaque couvercle son centre et ses m sommets.
            sommets = 4 * m + 2 * (m + 1);
            // Un point de bord sert à deux faces et à un couvercle : trois sommets.
            doubles = 0;
            triples = 2 * m;
        } else {
            // Deux anneaux de m + 1 sommets (la couture), plus les deux couvercles.
            sommets = 2 * (m + 1) + 2 * (m + 1);
            // Le point 0 de chaque cercle porte la couture : côté x2 + couvercle = 3.
            // Les m - 1 autres : côté + couvercle = 2.
            doubles = 2 * (m - 1);
            triples = 2;
        }

        long long triangles = 2 * m + 2 * m;
        long long octets = sommets * 44 + triangles * 6;

        std::cout << "CYLINDRE " << m << ' ' << mode << " SOMMETS " << sommets << " POSITIONS "
                  << positions << " DOUBLES " << doubles << " TRIPLES " << triples
                  << " TRIANGLES " << triangles << " OCTETS " << octets << '\n';
    }
    return 0;
}
