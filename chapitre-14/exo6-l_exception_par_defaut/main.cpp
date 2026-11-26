#include <iostream>
#include <string>

int main() {
    int n = 0;
    std::cin >> n;
    int cassesA = 0, cassesB = 0, repares = 0, casses = 0;
    int lignesA = 0, lignesB = 0;
    for (int i = 0; i < n; i++) {
        std::string nom, nature, etat;
        std::cin >> nom >> nature >> etat;
        bool monde = (nature == "MONDE");
        bool ecrit = (etat == "ECRIT");
        if (monde) lignesB++;
        else lignesA++;

        // A : sans ligne, l'objet subit la caméra. B : sans ligne, il ne la subit pas.
        bool okA = ecrit || monde;
        bool okB = ecrit || !monde;
        if (!okA) cassesA++;
        if (!okB) cassesB++;
        if (!okA && okB) repares++;
        if (okA && !okB) casses++;
        std::cout << nom << " A " << (okA ? "OK" : "CASSE") << " B " << (okB ? "OK" : "CASSE") << '\n';
    }
    std::cout << "CASSES A " << cassesA << '\n';
    std::cout << "CASSES B " << cassesB << '\n';
    std::cout << "REPARES " << repares << '\n';
    std::cout << "CASSES PAR L INVERSION " << casses << '\n';
    std::cout << "LIGNES A " << lignesA << '\n';
    std::cout << "LIGNES B " << lignesB << '\n';
    std::cout << "MOINS DE LIGNES "
              << (lignesA < lignesB ? "A" : (lignesB < lignesA ? "B" : "EGALITE")) << '\n';
    return 0;
}
