#include <iostream>
#include <vector>

typedef unsigned __int128 u128;

static void ecrire(u128 v) {
    if (v == 0) {
        std::cout << '0';
        return;
    }
    char tampon[64];
    int n = 0;
    while (v > 0) {
        tampon[n++] = static_cast<char>('0' + static_cast<int>(v % 10));
        v /= 10;
    }
    while (n > 0) {
        std::cout << tampon[--n];
    }
}

static u128 pgcd(u128 a, u128 b) {
    while (b != 0) {
        u128 r = a % b;
        a = b;
        b = r;
    }
    return a;
}

int main() {
    long long budget = 0;
    int n = 0;
    std::cin >> budget >> n;

    bool precedentExiste = false;
    u128 precedent = 0;

    for (int i = 0; i < n; i++) {
        long long c = 0;
        std::cin >> c;
        if (c < 1) {
            // Un côté invalide n'entre dans aucun autre calcul.
            std::cout << "COTE " << c << " INVALIDE\n";
            continue;
        }
        u128 texels = static_cast<u128>(c) * static_cast<u128>(c);
        u128 octets = texels * 4;
        bool dansBudget = budget >= 0 && octets <= static_cast<u128>(budget);

        std::cout << "COTE " << c << " TEXELS ";
        ecrire(texels);
        std::cout << " OCTETS ";
        ecrire(octets);
        std::cout << " BUDGET " << (dansBudget ? "OUI" : "NON");

        if (precedentExiste) {
            u128 g = pgcd(octets, precedent);
            u128 a = octets / g;
            u128 b = precedent / g;
            std::cout << " FACTEUR ";
            ecrire(a);
            if (b != 1) {
                std::cout << '/';
                ecrire(b);
            }
        }
        std::cout << '\n';
        precedent = octets;
        precedentExiste = true;
    }

    // La plus grande puissance de deux dont la carte tient dans le budget.
    long long meilleur = 0;
    for (long long s = 1; s <= (1LL << 40); s *= 2) {
        u128 octets = static_cast<u128>(s) * static_cast<u128>(s) * 4;
        if (budget >= 0 && octets <= static_cast<u128>(budget)) {
            meilleur = s;
        } else {
            break;
        }
    }
    if (meilleur == 0) {
        std::cout << "PLUS GRAND COTE AUCUN\n";
    } else {
        std::cout << "PLUS GRAND COTE " << meilleur << '\n';
    }
    return 0;
}
