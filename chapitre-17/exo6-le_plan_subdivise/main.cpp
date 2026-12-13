#include <iostream>
#include <vector>

struct Plan {
    long long d;
    long long sommets;
    long long triangles;
    long long octets;
};

int main() {
    int k = 0;
    std::cin >> k;

    if (k == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    std::vector<Plan> plans;

    for (int i = 0; i < k; i++) {
        long long d = 0;
        std::cin >> d;
        if (d < 1) {
            d = 1;
        }

        Plan p{};
        p.d = d;
        p.sommets = (d + 1) * (d + 1);
        p.triangles = 2 * d * d;
        // Un sommet pèse 44 octets, un triangle porte 3 index de 2 octets.
        p.octets = p.sommets * 44 + p.triangles * 6;
        plans.push_back(p);

        std::cout << "PLAN " << p.d << " SOMMETS " << p.sommets << " TRIANGLES " << p.triangles
                  << " OCTETS " << p.octets;

        // Un index de 16 bits nomme les sommets de 0 à 65535.
        long long dernier = p.sommets - 1;
        if (dernier > 65535) {
            std::cout << " INDEX DEBORDE " << (dernier % 65536) << '\n';
        } else {
            std::cout << " INDEX OK\n";
        }
    }

    const Plan& premier = plans.front();
    const Plan& dernier = plans.back();

    // On multiplie par 100 avant de diviser.
    long long croissanceSommets = dernier.sommets * 100 / premier.sommets;
    long long croissanceTriangles = dernier.triangles * 100 / premier.triangles;
    long long croissanceOctets = dernier.octets * 100 / premier.octets;

    std::cout << "CROISSANCE SOMMETS " << croissanceSommets << " TRIANGLES " << croissanceTriangles
              << " OCTETS " << croissanceOctets << '\n';

    // En cas d'égalité, la première dans l'ordre SOMMETS, TRIANGLES, OCTETS.
    const char* nom = "SOMMETS";
    long long meilleure = croissanceSommets;
    if (croissanceTriangles > meilleure) {
        meilleure = croissanceTriangles;
        nom = "TRIANGLES";
    }
    if (croissanceOctets > meilleure) {
        meilleure = croissanceOctets;
        nom = "OCTETS";
    }
    std::cout << "PLUS RAPIDE " << nom << '\n';
    return 0;
}
