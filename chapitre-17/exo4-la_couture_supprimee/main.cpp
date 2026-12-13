#include <iostream>
#include <vector>

int main() {
    long long m = 0, p = 0, largeur = 1, echantillons = 1;
    std::cin >> m >> p >> largeur >> echantillons;

    long long avec = (m + 1) * (p + 1);
    long long sans = m * (p + 1);

    std::cout << "SOMMETS AVEC " << avec << " SANS " << sans << '\n';
    std::cout << "ECONOMIE OCTETS " << 44 * (avec - sans) << '\n';

    std::vector<long long> texelsAvec;
    std::vector<long long> texelsSans;

    // On multiplie avant de diviser, en divisions entières.
    for (long long k = 0; k < echantillons; k++) {
        texelsAvec.push_back(largeur * ((m - 1) * echantillons + k) / (m * echantillons));
        texelsSans.push_back(largeur * (m - 1) * (echantillons - k) / (m * echantillons));
    }

    std::cout << "AVEC";
    for (long long t : texelsAvec) {
        std::cout << ' ' << t;
    }
    std::cout << '\n';

    std::cout << "SANS";
    for (long long t : texelsSans) {
        std::cout << ' ' << t;
    }
    std::cout << '\n';

    long long parcouruAvec = texelsAvec.back() - texelsAvec.front();
    long long parcouruSans = texelsSans.front() - texelsSans.back();
    std::cout << "PARCOURUS AVEC " << parcouruAvec << " SANS " << parcouruSans << '\n';

    if (texelsSans.back() < texelsSans.front()) {
        std::cout << "SENS SANS INVERSE\n";
    } else {
        std::cout << "SENS SANS DROIT\n";
    }
    return 0;
}
