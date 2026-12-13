#include <iostream>

int main() {
    int k = 0;
    std::cin >> k;

    if (k == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    for (int i = 0; i < k; i++) {
        long long m = 0, p = 0;
        std::cin >> m >> p;

        // On corrige avant de compter.
        if (m < 3) {
            m = 3;
        }
        if (p < 2) {
            p = 2;
        }

        // La grille a p + 1 rangées de m + 1 sommets.
        long long sommets = (m + 1) * (p + 1);

        // Un point par pôle, et m points par rangée du milieu : la couture double le premier.
        long long positions = 2 + (p - 1) * m;

        long long triangles = 2 * m * p;

        // Seules les cases des deux pôles ont un triangle dont deux coins se confondent :
        // le second triangle près du pôle nord, le premier près du pôle sud.
        long long plats = 2 * m;

        std::cout << "SPHERE " << m << ' ' << p << " SOMMETS " << sommets << " POSITIONS "
                  << positions << " TRIANGLES " << triangles << " PLATS " << plats << '\n';
    }
    return 0;
}
